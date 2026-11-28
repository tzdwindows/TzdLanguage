# `@JitToGpu` CUDA GPU JIT & Multi-Return: Architecture & Principles

<p align="right">
  <a href="Gpu-Jit-and-MultiReturn.md"><strong>English</strong></a> | <a href="Gpu-Jit-and-MultiReturn-zh.md"><strong>中文</strong></a>
</p>

TzdLang provides first-class **AST-to-CUDA/NVRTC GPU JIT compilation** via `@JitToGpu`, seamless **host/device bridging** (`gpu.inject`, `gpu.call_cpu`), **device-side `print`**, **zero-overhead GPU breakpoints**, and **multi-return tuple destructuring** (`ret (a, b, c);` / `(a, b, c) = fn();`) across both CPU and GPU execution engines.

---

## 1. Core Architecture & Compilation Pipeline

```mermaid
flowchart TD
    AST["@JitToGpu Function AST"] --> Analyzer["GpuAstAnalyzer<br/>(Array params, Map keys, Tuple arity)"]
    Analyzer --> Codegen["GpuCudaCodegen<br/>(AST -> CUDA C++ + Strict Isolation)"]
    Codegen -->|Missing gpu.inject| Defer["GpuDeferredCompileException<br/>(Defer until launch)"]
    Codegen -->|Deps discovered| Deps["Transitive __device__ helpers<br/>(Forward __inj_ctx / __cpu_ctx)"]
    Deps --> TU["CUDA Translation Unit"]
    TU --> NVRTC["NVRTC Compile -> PTX -> CUfunction Cache"]
    NVRTC --> Launch["Pooled Kernel Launch (m_devPool + ScalarSlot[64])"]
    Launch -->|cudaDeviceSynchronize| Flush["Flush stdout + Drain CPU Call Queue + Copy Outputs"]
```

### 1.1 Deferred Compilation for Dynamic `gpu.inject`
Because `gpu.inject("name", val)` is executed at runtime inside `main()` (after `@JitToGpu` functions are parsed and pre-registered), `compileFunction(funcName, allowDeferOnMissingInjected=true)` catches `GpuDeferredCompileException` whenever `gpu.<name>` is not yet injected. Compilation automatically completes on the first `launch()` after `gpu.inject()` has populated the schema, and invalidates cached `CUmodule`s only when an injected value's kind or object field layout changes.

### 1.2 Transitive Context Forwarding (`__TzdGpuInjCtx` & `__TzdGpuCpuCallCtx`)
When a `__global__` kernel calls `@JitToGpu` `__device__` helper functions that access `gpu.<injected>` or `gpu.call_cpu(...)`:
- A shared pass collects all transitive `sharedInjOrder` and `sharedCpuCalls` across the entire call graph (`root` + `depOrder`).
- If any `__device__` helper accesses injected state, `compileFunction` synthesizes `struct __TzdGpuInjCtx { ... };` at the top of the CUDA translation unit, initializes it in `__global__`, and forwards `__inj_ctx` (and `__cpu_ctx` when needed) through every `__tzd_dev_*` signature and call site.

### 1.3 Strict Isolation & Unified CPU-Style Diagnostics
- `GpuCudaCodegen` rejects unsupported host constructs (`new`, `class`, `try/catch`, `throw`, `lambda`, dynamic arrays, non-`gpu.*` method calls, and non-`@JitToGpu` function calls).
- Every compile-time rejection goes through `failAt(ctx, msg)`, which constructs a `TzdRuntimeException` carrying `[kernelName] [GPU] (file:line)` plus `g_CurrentInterpreter->getCallStackSnapshot()`, producing the exact same `Exception in thread "main"` stack trace, source line, and `^---` column caret as CPU-side errors.

### 1.4 Execution Speed Optimization (`m_devPool` & Zero-Malloc Marshaling)
- **Device Buffer Pool (`m_devPool`)**: Instead of calling synchronous `cudaMalloc` / `cudaFree` on every kernel launch, `acquireDevBuf()` reuses pooled device allocations matching `[needed, needed * 4 + 4096]` (up to 64 buffers), eliminating driver allocation overhead on repeated launches.
- **Stack-Allocated `ScalarSlot fixedSlots[64]`**: Eliminates per-launch heap `malloc`/`free` for scalar and pointer kernel parameters.
- **`thread_local` Staging Vectors**: Reuses `tlFloat`, `tlDouble`, `tlInt`, `tlLL`, and `tlU8` across launches for host/device type marshaling.

---

## 2. How `gpu.call_cpu` Works (Lock-Free Device-to-Host Queue)

Pausing an active CUDA warp mid-instruction to call arbitrary host TzdLang code risks warp deadlock. Instead, `gpu.call_cpu` uses a **lock-free device-to-host ring/queue**:
1. Before launch (only when `def.usesCpuCall` is true), the host allocates `d_cpuCallCount` (zeroed) and `d_cpuCallItems` (`__TzdGpuCpuCallItem { int funcId; int argCount; double args[8]; }`) from `m_devPool`.
2. On the GPU, `__tzd_cpu_call` atomically reserves a slot via `atomicAdd(ctx.count, 1)` and writes `funcId` and up to 8 numeric arguments.
3. Immediately after `cudaDeviceSynchronize()`, the host copies back the recorded calls and dispatches each target function in the active CPU `TzdInterpreter` scope via `g_CurrentInterpreter->callFunction(...)`.

---

## 3. How Device `print` Works

In CUDA NVRTC, `printf` resolves C++ overloaded functions at compile time:
- `compileFunction` prepends `__device__ __forceinline__ void __tzd_print_val(...)` overloads for `int`, `unsigned int`, `long long`, `unsigned long long`, `float`, `double`, `bool`, and `const char*`.
- `visitPrintFunExpr` decomposes `"text" + toString(x)` and multi-argument `print(a, b)` into a comma-separated sequence of `__tzd_print_val(...)` calls (followed by `printf("\n")` for `print`, omitted for `out`), while `fflush(stdout)` after `cudaDeviceSynchronize()` ensures immediate terminal output.

---

## 4. Zero-Overhead GPU Breakpoints

- **Fast Path (Zero Overhead)**: In `launch()`, if `!TzdDebugger::g_DebugActive || !TzdDebugger::hasAnyBreakpoints()` or `TzdDebugger::getBreakpointsInRange(file, startLine, endLine)` is empty, the unmodified full-speed `def.cuKernel` executes with **zero** extra parameters, **zero** device allocations, and **zero** instrumentation instructions.
- **On-Demand Debug Variant (`debugCuKernel`)**: When breakpoints fall inside `[startLine, endLine]`, `compileDebugKernel` compiles and caches a separate variant keyed by `debugBpKey`. At each breakpoint line, `emitBreakpointHook` inserts `if (atomicCAS(&__dbg_hit->hit, 0, 1) == 0)` to snapshot `__gid` and up to 16 live scalar locals/parameters.
- **Host Suspension**: After `cudaDeviceSynchronize()`, if `hostDbg.hit != 0`, `TzdDebugger::suspendAtGpuBreakpoint` uses an RAII `ScopeGuard` to temporarily push `_gpu_tid` and the captured GPU variables + `<kernel> [GPU]` stack frame, suspending the VS Code DAP debugger until `:c` resumes.

---

## 5. Multi-Return & Tuple Destructuring Principles (CPU & GPU)

- **Grammar (`Grammar/TzdLang.g4`)**: `TupleLiteralExpr` (`'(' expr ',' expr (',' expr)* ')'`) evaluates to a multi-element container; `TupleUnpackStmt` (`KW_VAR? '(' id (',' id)+ ')' '=' expr ';'`) unpacks it into existing or newly declared variables.
- **CPU Engines**:
  - **AST Interpreter**: `visitTupleLiteralExpr` constructs `TzdValue::ARRAY`; `visitTupleUnpackStmt` indexes and updates/declares variables in lexical scope.
  - **Bytecode VM**: `TupleLiteralExpr` emits `MAKE_ARRAY`; `TupleUnpackStmt` emits `DUP` -> `PUSH_INT i` -> `LOAD_INDEX` -> `STORE_LOCAL`/`STORE_VAR` -> `POP`.
  - **LLVM ORC JIT**: `TupleLiteralExprContext` is marked non-double in return-type inference (`astCanReturnObject` / `checkDecls`) and compiled via `rt_create_array` / `rt_array_push`; `visitTupleUnpackStmt` extracts elements via `rt_get_index_fast` and registers variables in `collectDeclaredVariables`.
- **GPU (`@JitToGpu`)**:
  - **`__device__` helpers**: Generates `struct __TzdGpuTuple_<fn> { T _0; T _1; ... };` returned in GPU registers; `(u, v) = helper(...)` unpacks `_t._0`, `_t._1` into local variables.
  - **`__global__` kernels**: Allocates `tupleCount` pooled output device buffers (`__out_t0`, `__out_t1`, ...), copies each back to host via `copyDeviceToNativeArray`, and returns a `TzdValue` array `[arr0, arr1, ...]` so `(a, b, c) = kernel<<<...>>>(...)` unpacks directly on CPU.

---

## 6. Usage Quick Reference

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

### C/C++ SDK API (`include/tzd/tzd.h` & `include/tzd/tzd.hpp`)
- `tzd_gpu_is_available()`, `tzd_gpu_set_debug(int)`, `tzd_gpu_get_debug()`
- `tzd_gpu_inject_double(...)`, `tzd_gpu_inject_double_array(...)`, `tzd_gpu_inject_object(...)`
- `tzd_gpu_compile(...)`, `tzd_gpu_get_cuda_source(...)`, `tzd_gpu_clear_pool()`, `tzd_gpu_reset()`
- C++20 wrapper: `tzd::GpuJit`.
