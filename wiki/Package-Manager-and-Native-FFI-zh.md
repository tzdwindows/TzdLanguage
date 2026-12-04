# `tzdpkg` 包管理器、跨平台 Native FFI 与安全缓存架构

<p align="right">
  <a href="Package-Manager-and-Native-FFI.md"><strong>English</strong></a> | <a href="Package-Manager-and-Native-FFI-zh.md"><strong>中文</strong></a>
</p>

> 返回 [Wiki 首页](Home-zh.md)

本文档详细介绍 TzdLanguage 的现代包管理器 **`tzdpkg`**、跨平台 **`native fun`** FFI 绑定、`Load_TzdNative` 原生库初始化钩子、类方法按参数个数（Arity）重载，以及带密码学防篡改与 ANTLR4 解析跳过的 `.tzdjit` 缓存体系。

---

## 1. `tzdpkg` 包管理器 CLI

`tzdpkg`（位于 `x64/Release/tzdpkg.exe` 或 `dist/bin/tzdpkg.exe`）用于创建、打包、校验、安装与预热 `.tzdpkg` 包文件。包文件采用 zlib 压缩并附带全量 SHA-256 完整性校验，安装至 `tzd_packages/<name>/`。

### 常用命令速查

| 命令 | 说明 |
| :--- | :--- |
| `tzdpkg init [name] [--native]` | 创建新包脚手架（`tzdpkg.json`、`src/<name>.tzd`；带 `--native` 时额外生成 `native/<name>_native.cpp`） |
| `tzdpkg add-native [dir] <lib1> [...] [--platform win\|linux\|macos]` | 复制一个或多个 `.dll` / `.so` / `.dylib` 到 `native/` 并自动写入 `tzdpkg.json`（别名：`add-dll`） |
| `tzdpkg pack [dir] [-o out.tzdpkg]` | 将包目录打包为压缩且带 SHA-256 校验的 `.tzdpkg` 归档文件 |
| `tzdpkg install <pkg.tzdpkg\|dir> [--force] [--no-cache]` | 校验并解压至 `tzd_packages/<name>/`，关联当前平台的原生库，并自动预热 JIT + ANTLR4 缓存 |
| `tzdpkg uninstall <name>` | 从本地 `tzd_packages/` 卸载指定包 |
| `tzdpkg list` | 列出所有已安装包、版本、原生库数量与入口文件 |
| `tzdpkg info <pkg.tzdpkg\|name>` | 查看 `.tzdpkg` 归档或已安装包清单、文件列表及 SHA-256 摘要 |
| `tzdpkg cache [name]` | 为指定包或全部已安装包重新预热 `.tzdjit` 缓存 |

---

## 2. `tzdpkg.json` 清单格式与多 DLL 依赖

```json
{
  "name": "fast_math",
  "version": "1.0.0",
  "description": "A TzdLanguage native package",
  "author": "TzdDeveloper",
  "entry": "src/fast_math.tzd",
  "native_dlls": [
    "native/fast_math_native.dll",
    "native/helper_dep.dll"
  ],
  "native": {
    "windows": [
      "native/fast_math_native.dll",
      "native/helper_dep.dll"
    ],
    "linux": ["native/libfast_math_native.so"],
    "macos": ["native/libfast_math_native.dylib"]
  },
  "cache_targets": []
}
```

- `name` *(必填)*：包名（仅允许 ASCII 字母、数字、`_`、`-`），对应 `tzd_packages/<name>/`。
- `version` / `description` / `author`：版本与元信息。
- `entry`：包入口 `.tzd` 相对路径（如 `"src/fast_math.tzd"`）。
- `native`：按平台声明原生库路径列表（支持 `"windows"` / `"win"`、`"linux"`、`"macos"` / `"darwin"`；也支持扁平键 `"native_win"`、`"native_linux"`、`"native_macos"`）。
- `native_dlls`：兼容旧版的扁平原生库列表。
- `cache_targets`：安装时额外预编译的 `.tzd` 文件列表；为空时自动缓存 `entry` 及其递归 `import` 的子模块。

### 添加多个 DLL 依赖

当原生模块依赖多个动态库（例如主绑定 DLL 依赖第三方 `sqlite3.dll`、`zlib1.dll`）时，可使用：

```powershell
.\x64\Release\tzdpkg.exe add-native fast_math path\to\sqlite3.dll path\to\zlib1.dll
```

`tzdpkg install` 会把当前宿主平台的全部原生库统一整理到 `tzd_packages/<name>/native/`，运行时通过 `LoadLibraryExW(..., LOAD_WITH_ALTERED_SEARCH_PATH)` 加载，因此同目录下的传递性依赖 DLL 会被 Windows 自动解析。

---

## 3. 模块化跨平台 `native fun` 语法

推荐将包内声明（包括 `native fun` 与 `class`）放入 `module <pkg> { ... }` 中，避免污染全局符号表：

```tzd
// src/fast_math.tzd
module fast_math {
    native fun native_add(double a, double b) -> double (
        dll_win="fast_math_native.dll",
        dll_linux="libfast_math_native.so",
        dll_macos="libfast_math_native.dylib",
        fun="tzd_native_add",
        prototype=1,
        type="double,double"
    );

    fun add_one(double x) -> double {
        ret native_add(x, 1.0);
    }

    class Calculator {
        native fun mul(double a, double b) -> double (
            dll_win="fast_math_native.dll",
            dll_linux="libfast_math_native.so",
            dll_macos="libfast_math_native.dylib",
            fun="tzd_native_mul",
            prototype=1,
            type="double,double"
        );
    }
}
```

在其他脚本中按模块名导入并调用：

```tzd
import "fast_math" from fast_math;

fun main() {
    print(add_one(41.0));
}
```

- **属性括号**：`native fun` 属性列表必须使用小括号 `(...)` 并以分号 `;` 结尾。
- **平台自动选择**：
  - Windows：`dll_win` → `win` → `windows` → `dll`
  - Linux：`dll_linux` → `linux` → `so` → `dll`
  - macOS：`dll_macos` → `macos` → `dylib` → `dll`

---

## 4. `Load_TzdNative` 原生库初始化钩子（类比 Java `JNI_OnLoad`）

每个原生 DLL / `.so` / `.dylib` 被首次加载到内存时，Tzd 运行时都会自动扫描其中是否导出了 `Load_TzdNative` 函数。若存在，则立即调用一次（同一库句柄生命周期内仅触发一次），并传入当前上下文 `tzd_context_t*`、TNI 函数表 `tzd_env_t` 与保留指针 `void* reserved`：

```cpp
#include "tzd/tzd_tni.h"

extern "C" __declspec(dllexport) int Load_TzdNative(
    tzd_context_t* ctx,
    tzd_env_t env,
    void* reserved)
{
    (void)reserved;
    // 可通过 env->FindClass / env->RegisterNatives / env->NewGlobalRef 等完成原生注册与初始化
    // 返回 >= 0 表示成功；返回 < 0 将中止加载并抛出运行时错误
    return 0;
}

extern "C" __declspec(dllexport) double tzd_native_add(double a, double b) {
    return a + b;
}
```

> 若仅需独立编译而不依赖 `include/tzd/tzd_tni.h`，`tzdpkg init <name> --native` 生成的模板已通过 `__has_include("tzd/tzd_tni.h")` 自动提供前向声明兼容。若需调用 `env->...` 方法表，编译时加上 `/I<tzd_root>\include` 即可。

---

## 5. 类方法按参数个数（Arity）重载与 JIT 类型一致性

TzdLang 支持在同一类中定义同名但参数个数不同的方法（包括实例方法、静态方法、`native fun` 方法及子类继承/单重载覆盖）：

```tzd
class Database {
    fun query(string sql) -> string {
        ret "simple:" + sql;
    }

    fun query(string sql, params) -> string {
        ret "bound:" + sql + " (" + toString(len(params)) + ")";
    }

    fun isOpen() -> bool {
        ret true;
    }
}
```

- 解释器分发表（`tzdDispatch`）、字节码虚拟机与 LLVM JIT 多态内联缓存（`rt_tzd_call_method_ic`）均按 `(methodName, argCount)` 精确派发并保留各自的 `jittedPtr`。
- 带 `-> bool` 返回类型标注的类方法在 JIT 编译下直接以 `TzdValue::BOOL` 装箱返回，不再与 `double` 发生类型冲突。

---

## 6. 签名 `.tzdjit` 缓存、ANTLR4 解析跳过与标准库预热

- **密码学防篡改**：`jit_cache/*.tzdjit` 缓存文件在落盘时使用 **HMAC-SHA256**（密钥受 Windows **DPAPI** `CryptProtectData` 保护并绑定本地密钥文件）进行签名校验；任何被外部篡改或损坏的二进制缓存都会被自动拒绝并回退重新编译。
- **ANTLR4 词法/语法分析跳过**：符合条件（纯函数/类声明且无顶层副作用）的模块会将元信息直接序列化进 `.tzdjit`；二次 `import` 命中缓存时直接跳过 ANTLR4 词法/语法分析与 LLVM 编译，直达模块加载。
- **标准库一键预热**：在 `TzdTools.exe` CLI 中执行 `cache-stdlib` 即可批量预编译并缓存全部标准库模块，并由标准终端进度条库 `TzdProgressBar` 实时渲染编译进度。
