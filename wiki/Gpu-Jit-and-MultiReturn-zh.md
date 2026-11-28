# `@JitToGpu` CUDA GPU JIT 与多返回值解构：底层架构与实现原理

<p align="right">
  <a href="Gpu-Jit-and-MultiReturn.md"><strong>English</strong></a> | <a href="Gpu-Jit-and-MultiReturn-zh.md"><strong>中文</strong></a>
</p>

TzdLang 通过 `@JitToGpu` 注解提供原生 **AST 到 CUDA/NVRTC GPU 即时编译** 能力，结合 `gpu.inject` 宿主注入、`gpu.call_cpu` GPU 调 CPU 回调、设备端 `print` 打印、**无断点零开销 GPU 断点调试**，以及全执行引擎通用的**多返回值与解构赋值**（`ret (a, b, c);` / `(a, b, c) = fn();`）。

---

## 1. 核心编译与执行管线原理

```mermaid
flowchart TD
    AST["@JitToGpu 函数 AST"] --> Analyzer["GpuAstAnalyzer<br/>(扫描数组参数、Map 键、元组维度)"]
    Analyzer --> Codegen["GpuCudaCodegen<br/>(AST -> CUDA C++ 与严格上下文隔离)"]
    Codegen -->|未注入 gpu.inject| Defer["GpuDeferredCompileException<br/>(延迟到 launch 时编译)"]
    Codegen -->|发现设备端依赖| Deps["传递分析 __device__ 辅助函数<br/>(自动透传 __inj_ctx / __cpu_ctx)"]
    Deps --> TU["CUDA 编译单元 (TU)"]
    TU --> NVRTC["NVRTC 实时编译 -> PTX -> CUfunction 缓存"]
    NVRTC --> Launch["显存池加速启动 (m_devPool + ScalarSlot[64])"]
    Launch -->|cudaDeviceSynchronize| Flush["刷新设备 stdout + 派发 CPU 回调队列 + 回传结果"]
```

### 1.1 针对动态 `gpu.inject` 的延迟编译机制
由于 `gpu.inject("name", val)` 通常在 `main()` 运行期才执行（晚于全局函数声明扫描阶段），当 `compileFunction(funcName, allowDeferOnMissingInjected=true)` 在预编译阶段遇到尚未注入的 `gpu.<name>` 时，会抛出内部哨兵异常 `GpuDeferredCompileException` 并安全延迟；等到 `main()` 完成 `gpu.inject()` 并首次调用 `launch()` 时再完成最终编译。若后续再次注入但字段布局未变，直接复用已编译的 `CUmodule`；仅当注入类型或对象字段 Schema 发生变化时才使对应核函数缓存失效。

### 1.2 跨 `__device__` 辅助函数的传递上下文透传 (`__TzdGpuInjCtx` / `__TzdGpuCpuCallCtx`)
当 `__global__` 核函数调用了 `@JitToGpu` `__device__` 辅助函数，且辅助函数内部访问了 `gpu.<injected>` 或调用了 `gpu.call_cpu(...)` 时：
- `compileFunction` 在整条依赖图（`root` 与全部 `depOrder`）上共享 `sharedInjOrder` 与 `sharedCpuCalls` 集合。
- 若存在 `__device__` 函数访问注入对象，编译器自动在 CUDA 编译单元顶部合成 `struct __TzdGpuInjCtx { ... };`，在 `__global__` 核函数入口用传入参数初始化该结构体，并在所有 `__tzd_dev_*` 函数声明、定义与调用点自动透传 `__inj_ctx`（以及按需透传 `__cpu_ctx`），彻底避免参数丢失。

### 1.3 严格上下文隔离与 CPU 一致性异常栈定位
- `GpuCudaCodegen` 在转译阶段严格封禁 `new`、`class`、`try/catch`、`throw`、Lambda、动态数组字面量、非 `gpu.*` 对象方法调用以及非 `@JitToGpu` 函数直接调用。
- 所有编译错误统一经由 `failAt(ctx, msg)` 构造 `TzdRuntimeException`，将 `currentFunc.name + " [GPU] (file:line)"` 压入 `g_CurrentInterpreter->getCallStackSnapshot()` 栈快照，使 GPU 报错输出与 CPU 端完全一致（包含 `Exception in thread "main" Tzd 运行时错误:`、`at ... [GPU] (file:line)`、出错源码行以及 `^--- 这里` 列指针）。

### 1.4 执行性能优化原理（`m_devPool` 显存池与零堆分配）
- **设备端显存池 (`m_devPool`)**：传统每次核函数调用都执行 `cudaMalloc` / `cudaFree` 会带来高昂的 CUDA 驱动同步开销。`TzdGpuJitManager` 维护可复用显存池（按 `[needed, needed * 4 + 4096]` 区间匹配复用，上限 64 块），在高频调用场景下彻底消除重复 `cudaMalloc`/`cudaFree` 开销。
- **栈上标量槽 (`ScalarSlot fixedSlots[64]`)**：所有标量与设备指针参数直接写入栈上联合体数组，零 `malloc`/`free` 堆分配。
- **`thread_local` 暂存向量**：`tlFloat`、`tlDouble`、`tlInt`、`tlLL`、`tlU8` 在多次调用间复用容量，避免 `double` 与 `float`/`int`/`bool` 转换时的重复内存分配。

---

## 2. `gpu.call_cpu` 无锁设备端回调队列原理

CUDA 线程束（Warp）在核函数执行中途无法安全挂起等待单线程执行任意宿主脚本（极易引发 SIMT 死锁）。因此 `gpu.call_cpu` 采用**设备端无锁并发队列 + 同步后主机批量派发**架构：
1. **队列分配**：仅当核函数或其依赖使用了 `gpu.call_cpu` 或注入 CPU 函数时，宿主才从显存池分配 `d_cpuCallCount`（清零）与 `d_cpuCallItems`（`__TzdGpuCpuCallItem { int funcId; int argCount; double args[8]; }`）。
2. **设备端无锁入队**：GPU 线程调用 `__tzd_cpu_call` 时通过 `atomicAdd(ctx.count, 1)` 原子抢占槽位，写入目标 `funcId` 与最多 8 个数值参数。
3. **主机端同步派发**：`cudaDeviceSynchronize()` 完成后立即将有效条目回传主机，在当前 `TzdInterpreter` 作用域中查找目标函数并通过 `g_CurrentInterpreter->callFunction(...)` 顺序执行，可安全读写 CPU 全局变量、文件或对象。

---

## 3. 设备端 `print` / `out` / `printf` 实现原理

CUDA NVRTC 设备端原生支持 `printf` 与 C++ 编译期函数重载：
- `compileFunction` 在编译单元顶部注入 `__device__ __forceinline__ void __tzd_print_val(...)` 重载族（覆盖 `int`、`unsigned int`、`long long`、`unsigned long long`、`float`、`double`、`bool`、`const char*`）。
- `visitPrintFunExpr` 递归拆解 `"..." + toString(x)` 拼接与多参数 `print(a, b)`，按顺序生成逗号表达式 `(__tzd_print_val(...), ..., printf("\n"))`（`out` 不加 `\n`），并在 `cudaDeviceSynchronize()` 后立即执行 `fflush(stdout)` 刷新输出。

---

## 4. 无断点零开销 GPU 断点调试原理

- **无断点零损耗快速路径**：在 `launch()` 入口仅做一次轻量判定 `TzdDebugger::g_DebugActive && TzdDebugger::hasAnyBreakpoints()`，若未开启调试或 `TzdDebugger::getBreakpointsInRange(file, startLine, endLine)` 返回空，直接发射未插桩的原速 `def.cuKernel`，**不增加任何内核参数、不分配任何调试缓冲、不执行任何额外设备指令**。
- **按需编译独立调试变体 (`debugCuKernel`)**：当 `@JitToGpu` 函数体内存在断点行时，`compileDebugKernel` 按断点行集合键 `debugBpKey` 编译并缓存独立调试变体。`emitBreakpointHook` 在命中断点行前插入 `if (atomicCAS(&__dbg_hit->hit, 0, 1) == 0)`，仅由首个到达该行的线程捕获 `__gid`、行号与最多 16 个当前可见标量/参数变量。
- **宿主 RAII 挂起**：`cudaDeviceSynchronize()` 后若 `hostDbg.hit != 0`，`TzdDebugger::suspendAtGpuBreakpoint` 通过 RAII `ScopeGuard` 将 `_gpu_tid`、GPU 线程变量及 `"<kernel> [GPU]"` 栈帧临时压入解释器并发送 `*BREAK*` 挂起 VS Code DAP；用户点击继续后自动析构恢复现场。

---

## 5. 多返回值与解构赋值全引擎统一原理（CPU & GPU）

- **文法层 ([TzdLang.g4](file:///d:/cppp/TzdLanguage-main/Grammar/TzdLang.g4))**：`TupleLiteralExpr`（`'(' expr ',' expr (',' expr)* ')'`）构造多值容器；`TupleUnpackStmt`（`KW_VAR? '(' id (',' id)+ ')' '=' expr ';'`）负责接收解构。
- **CPU 三引擎**：
  - **AST 解释器**：`visitTupleLiteralExpr` 构造 `TzdValue::ARRAY`；`visitTupleUnpackStmt` 按作用域链更新已有变量或在当前作用域声明新变量。
  - **字节码 VM**：`TupleLiteralExpr` 编译为 `MAKE_ARRAY`；`TupleUnpackStmt` 编译为 `DUP` -> `PUSH_INT i` -> `LOAD_INDEX` -> `STORE_LOCAL`/`STORE_VAR` -> `POP`。
  - **LLVM ORC JIT**：在返回类型推导（`astCanReturnObject` / `checkDecls`）中将元组字面量标记为非标量对象，`collectDeclaredVariables` 自动收集解构变量，`visitTupleUnpackStmt` 通过 `rt_get_index_fast` 提取各元素并写入局部/全局槽。
- **GPU (`@JitToGpu`)**：
  - **`__device__` 辅助函数**：自动合成寄存器返回结构体 `struct __TzdGpuTuple_<fn> { T _0; T _1; ... };`，GPU 核函数内 `(u, v) = helper(...)` 直接解包结构体字段。
  - **`__global__` 核函数**：在显存池分配 `tupleCount` 个独立输出缓冲区（`__out_t0`, `__out_t1`, ...），回传主机后打包为 `[arr0, arr1, ...]`，CPU 端直接通过 `(sumArr, diffArr, prodArr) = kernel<<<...>>>(...)` 一次性解构接收。

---

## 6. 使用速查与 C/C++ SDK API

```tzdlang
@JitToGpu
fun gpu_swap_add(gpu, x, y) {
    ret (y + 1.0, x + 2.0);
}

@JitToGpu
fun gpu_multi_kernel(gpu, a: f32[], b: f32[]) {
    var i = gpu.global_id();
    (u, v) = gpu_swap_add(a[i], b[i]);
    if (i == 0) {
        print("u=" + toString(u) + " v=" + toString(v));
    }
    ret (u + v, u - v, u * v);
}

fun main() {
    gpu.inject("offset", 5.0);
    var a = [1.0, 2.0, 3.0, 4.0];
    var b = [10.0, 20.0, 30.0, 40.0];
    (sumArr, diffArr, prodArr) = gpu_multi_kernel<<<grid: 1, block: 4>>>(a, b);
}
```

- **C API ([tzd.h](file:///d:/cppp/TzdLanguage-main/include/tzd/tzd.h))**：`tzd_gpu_is_available()`、`tzd_gpu_set_debug()`、`tzd_gpu_get_debug()`、`tzd_gpu_inject_double()`、`tzd_gpu_inject_double_array()`、`tzd_gpu_inject_object()`、`tzd_gpu_compile()`、`tzd_gpu_get_cuda_source()`、`tzd_gpu_clear_pool()`、`tzd_gpu_reset()`。
- **C++20 封装 ([tzd.hpp](file:///d:/cppp/TzdLanguage-main/include/tzd/tzd.hpp))**：`tzd::GpuJit`。
