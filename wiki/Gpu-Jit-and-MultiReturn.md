# `@JitToGpu` CUDA GPU JIT & Multi-Return Guide

<p align="right">
  <a href="Gpu-Jit-and-MultiReturn.md"><strong>English</strong></a> | <a href="Gpu-Jit-and-MultiReturn-zh.md"><strong>中文</strong></a>
</p>

TzdLang provides first-class **AST-to-CUDA/NVRTC GPU JIT compilation** via `@JitToGpu`, seamless **host/device bridging** (`gpu.inject`, `gpu.call_cpu`), **device-side `print`**, **zero-overhead GPU breakpoints**, and **multi-return tuple destructuring** (`ret (a, b, c);` / `(a, b, c) = fn();`) across both CPU and GPU execution engines.

---

## 1. `@JitToGpu` Kernel & Device Functions

Annotate any numeric function with `@JitToGpu` to compile it to CUDA PTX at runtime via NVRTC:

```tzdlang
@JitToGpu
fun gpu_scale_add(x: f32, y: f32) -> f32 {
    return x * 2.0 + y;
}

@JitToGpu
fun vector_fused(gpu, a: f32[], b: f32[]) -> f32 {
    var i = gpu.global_id();
    return gpu_scale_add(a[i], b[i]);
}

fun main() {
    var a = [1.0, 2.0, 3.0, 4.0];
    var b = [10.0, 20.0, 30.0, 40.0];

    // Explicit CUDA launch syntax
    var c1 = vector_fused<<<grid: 1, block: 64>>>(a, b);

    // Implicit CPU-style call (auto grid/block)
    var c2 = vector_fused(a, b);
}
```

### Strict GPU Context Isolation
- GPU kernels can only call other `@JitToGpu` functions, `gpu.*` intrinsics, `gpu.math.*` math functions, or explicitly bridged `gpu.call_cpu(...)` callbacks.
- Direct calls to CPU-only functions fail compilation immediately with a CPU-style `TzdRuntimeException` stack trace, exact file/line, and column caret (`^---`).

---

## 2. Host Injection (`gpu.inject`) & Batch `Map` Return

Inject CPU scalars, arrays, `Map`s, pure-numeric class instances, or functions into `gpu.<name>`:

```tzdlang
gpu.inject("offset", 5.0);
gpu.inject("lut", [100.0, 200.0, 300.0, 400.0]);
gpu.inject("cfg", { "gain": 2.0, "bias": 1.0 });
gpu.inject("obj", pObj); // Supports gpu.obj.field and gpu.obj.toString()
```

Static `Map` returns act as multi-output array containers:
```tzdlang
@JitToGpu
fun trig_batch(gpu, angles: f32[]) -> Map {
    var i = gpu.global_id();
    var a = angles[i];
    return {
        "sin": gpu.math.sin(a),
        "cos": gpu.math.cos(a),
        "tan": gpu.math.tan(a)
    };
}
```

---

## 3. Device `print` & GPU-to-CPU Callbacks (`gpu.call_cpu`)

- **Device `print` / `out` / `printf`**: Automatically dispatches overloaded `__tzd_print_val` helpers for `int`, `long long`, `float`, `double`, `bool`, and string literals/concatenation (`"i=" + toString(i)`).
- **GPU-to-CPU Execution (`gpu.call_cpu`)**:
  - `gpu.call_cpu("cpu_fn", arg0, ...)` or `gpu.call_cpu(cpu_fn, arg0, ...)`
  - `gpu.inject("alias", cpu_fn)` followed by `gpu.alias(arg0, ...)`
  - Lock-free device queue collects calls from GPU threads and executes them on the host CPU context immediately after `cudaDeviceSynchronize()`.

---

## 4. Zero-Overhead GPU Breakpoints & `TZD_GPU_DEBUG`

- **Zero-Overhead Breakpoints**: When `TzdDebugger::g_DebugActive` is false or no breakpoints lie inside the `@JitToGpu` function range, the unmodified full-speed CUDA kernel runs with zero instrumentation overhead. When a breakpoint is set inside a `@JitToGpu` function, an instrumented debug variant is compiled on demand, capturing `_gpu_tid` and live GPU scalar variables and pausing the VS Code DAP debugger at the exact GPU source line.
- **Debug Telemetry (`TZD_GPU_DEBUG=1` or `gpuDebug: true` in `launch.json`)**: Prints generated CUDA C++ source, kernel launch grid/block, elapsed milliseconds, device memory pool count, and CPU callback traces.

---

## 5. Multi-Return & Tuple Destructuring (CPU & GPU)

Supported across AST Interpreter, Bytecode VM, LLVM ORC JIT, and `@JitToGpu`:

```tzdlang
fun cpu_multi(x) {
    ret (x + 1, x * 2, x * x);
}

@JitToGpu
fun gpu_multi_kernel(gpu, a: f32[], b: f32[]) {
    var i = gpu.global_id();
    ret (a[i] + b[i], a[i] - b[i], a[i] * b[i]);
}

fun main() {
    (a, b, c) = cpu_multi(5);
    var (x, y) = cpu_multi(2);
    (sumArr, diffArr, prodArr) = gpu_multi_kernel<<<grid: 1, block: 64>>>(arr1, arr2);
}
```

---

## 6. C/C++ SDK GPU API (`tzd.h` / `tzd.hpp`)

- `tzd_gpu_is_available()`, `tzd_gpu_set_debug(int)`, `tzd_gpu_get_debug()`
- `tzd_gpu_inject_double(...)`, `tzd_gpu_inject_double_array(...)`, `tzd_gpu_inject_object(...)`
- `tzd_gpu_compile(...)`, `tzd_gpu_get_cuda_source(...)`, `tzd_gpu_clear_pool()`, `tzd_gpu_reset()`
- C++20 wrapper class: `tzd::GpuJit` in `include/tzd/tzd.hpp`.
