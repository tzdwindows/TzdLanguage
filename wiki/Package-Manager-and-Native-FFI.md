# `tzdpkg` Package Manager, Cross-Platform Native FFI & Signed JIT Cache

<p align="right">
  <a href="Package-Manager-and-Native-FFI.md"><strong>English</strong></a> | <a href="Package-Manager-and-Native-FFI-zh.md"><strong>中文</strong></a>
</p>

> Back to [Wiki Home](Home.md)

This page documents TzdLanguage's **`tzdpkg`** package manager, cross-platform **`native fun`** FFI bindings, the **`Load_TzdNative`** library initialization hook, class method arity overloading, and the cryptographically signed `.tzdjit` cache with ANTLR4-bypass loading.

---

## 1. `tzdpkg` Package Manager CLI

`tzdpkg` (`x64/Release/tzdpkg.exe` or `dist/bin/tzdpkg.exe`) scaffolds, packs, verifies, installs, and pre-warms `.tzdpkg` packages. Archives use zlib compression with SHA-256 integrity verification and install into `tzd_packages/<name>/`.

### Command Reference

| Command | Description |
| :--- | :--- |
| `tzdpkg init [name] [--native]` | Scaffold a new package (`tzdpkg.json`, `src/<name>.tzd`, and `native/<name>_native.cpp` with `--native`) |
| `tzdpkg add-native [dir] <lib1> [...] [--platform win\|linux\|macos]` | Copy one or more `.dll` / `.so` / `.dylib` dependencies into `native/` and register them in `tzdpkg.json` (alias: `add-dll`) |
| `tzdpkg pack [dir] [-o out.tzdpkg]` | Compress a package directory into a SHA-256 verified `.tzdpkg` archive |
| `tzdpkg install <pkg.tzdpkg\|dir> [--force] [--no-cache]` | Verify, extract to `tzd_packages/<name>/`, stage platform native libraries, and warm JIT + ANTLR4 caches |
| `tzdpkg uninstall <name>` | Remove an installed package from `tzd_packages/` |
| `tzdpkg list` | List installed packages, versions, native library counts, and entrypoints |
| `tzdpkg info <pkg.tzdpkg\|name>` | Inspect manifest metadata, file entries, and SHA-256 digest |
| `tzdpkg cache [name]` | Re-warm `.tzdjit` caches for one or all installed packages |

---

## 2. `tzdpkg.json` Manifest & Multiple DLL Dependencies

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

- `name` *(required)*: Package identifier (ASCII letters, digits, `_`, `-`), installed under `tzd_packages/<name>/`.
- `version` / `description` / `author`: Package metadata.
- `entry`: Relative path to the entrypoint `.tzd` module (e.g. `"src/fast_math.tzd"`).
- `native`: Platform-specific library lists (`"windows"` / `"win"`, `"linux"`, `"macos"` / `"darwin"`; flat keys `"native_win"`, `"native_linux"`, `"native_macos"` are also supported).
- `native_dlls`: Legacy flat list of native library paths (kept for compatibility).
- `cache_targets`: Optional list of `.tzd` files to pre-compile on install; when empty, `entry` and its imported submodules are cached automatically.

### Adding Multiple DLL Dependencies

When a native package depends on multiple shared libraries (such as a binding DLL plus third-party dependencies like `sqlite3.dll` or `zlib1.dll`):

```powershell
.\x64\Release\tzdpkg.exe add-native fast_math path\to\sqlite3.dll path\to\zlib1.dll
```

During `tzdpkg install`, all native libraries for the host OS are staged into `tzd_packages/<name>/native/`. On Windows, the runtime loads them via `LoadLibraryExW(..., LOAD_WITH_ALTERED_SEARCH_PATH)` so sibling DLL dependencies in `native/` resolve automatically.

---

## 3. Modular Cross-Platform `native fun` Syntax

Place package declarations — including `native fun` and `class` definitions — inside `module <pkg> { ... }` so symbols stay scoped:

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

Import and call module exports from another script using `import "<pkg>" from <module>;`:

```tzd
import "fast_math" from fast_math;

fun main() {
    print(add_one(41.0));
}
```

- **Parentheses syntax**: `native fun` attributes must use parentheses `(...)` and end with `;`.
- **Host OS resolution order**:
  - Windows: `dll_win` → `win` → `windows` → `dll`
  - Linux: `dll_linux` → `linux` → `so` → `dll`
  - macOS: `dll_macos` → `macos` → `dylib` → `dll`

---

## 4. `Load_TzdNative` Initialization Hook (JNI_OnLoad-Style)

Whenever a native `.dll` / `.so` / `.dylib` is first loaded into memory, the Tzd runtime checks whether it exports `Load_TzdNative`. If present, it is invoked **once per loaded library handle** with the active `tzd_context_t*`, the TNI function table `tzd_env_t`, and `void* reserved`:

```cpp
#include "tzd/tzd_tni.h"

extern "C" __declspec(dllexport) int Load_TzdNative(
    tzd_context_t* ctx,
    tzd_env_t env,
    void* reserved)
{
    (void)reserved;
    // Use env->FindClass, env->RegisterNatives, env->NewGlobalRef, etc.
    // Return >= 0 on success; return < 0 to abort loading with a runtime error.
    return 0;
}

extern "C" __declspec(dllexport) double tzd_native_add(double a, double b) {
    return a + b;
}
```

> The scaffold generated by `tzdpkg init <name> --native` uses `__has_include("tzd/tzd_tni.h")` so it compiles both standalone and with `/I<tzd_root>\include`.

---

## 5. Class Method Arity Overloading & `-> bool` JIT Return Typing

Classes support overloading methods by parameter count (arity) across instance methods, static methods, `native fun` methods, and subclass overrides:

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

- The dispatch table (`tzdDispatch`), bytecode VM, and LLVM JIT polymorphic inline cache (`rt_tzd_call_method_ic`) all resolve overloads by `(methodName, argCount)` and track per-overload `jittedPtr` entries.
- Class methods annotated with `-> bool` box LLVM `i1` return values as `TzdValue::BOOL` directly in JIT mode.

---

## 6. Signed `.tzdjit` Cache, ANTLR4-Bypass & `cache-stdlib`

- **Tamper-Resistant Signing**: `jit_cache/*.tzdjit` artifacts are authenticated with **HMAC-SHA256** using a key protected by Windows **DPAPI** (`CryptProtectData`); tampered or corrupted cache files are rejected and cleanly recompiled.
- **ANTLR4-Bypass Module Loading**: Eligible modules store serialized AST/class/function metadata inside `.tzdjit`, allowing warm `import`s to skip ANTLR4 lexing/parsing as well as LLVM compilation.
- **One-Command Stdlib Pre-Warming**: Run `cache-stdlib` in `TzdTools.exe` to pre-compile and sign all standard library modules with live `TzdProgressBar` terminal progress rendering.
