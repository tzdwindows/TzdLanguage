# `@JitToGpu` CUDA GPU JIT 与多返回值解构指南

<p align="right">
  <a href="Gpu-Jit-and-MultiReturn.md"><strong>English</strong></a> | <a href="Gpu-Jit-and-MultiReturn-zh.md"><strong>中文</strong></a>
</p>

TzdLang 通过 `@JitToGpu` 注解提供原生 **AST 到 CUDA/NVRTC GPU 即时编译** 能力，支持 `<<<grid: G, block: B>>>` 启动语法、`gpu.inject` 宿主注入、`gpu.call_cpu` GPU 调 CPU 回调、设备端 `print` 打印、**零开销 GPU 断点调试**，以及全执行引擎通用的**多返回值与解构赋值**（`ret (a, b, c);` / `(a, b, c) = fn();`）。

---

## 1. `@JitToGpu` 核函数与 GPU 端函数

使用 `@JitToGpu` 标记纯数值函数即可在运行期通过 NVRTC 编译为 CUDA PTX 并缓存复用：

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

    // 显式 CUDA 网格/块配置启动
    var c1 = vector_fused<<<grid: 1, block: 64>>>(a, b);

    // 隐式 CPU 风格调用（自动推导 grid/block）
    var c2 = vector_fused(a, b);
}
```

### 严格 GPU 上下文隔离与精确报错
- GPU 端函数仅允许调用其他 `@JitToGpu` 函数、`gpu.*` 内建接口、`gpu.math.*` 数学库或显式桥接的 `gpu.call_cpu(...)`。
- 若直接调用非 GPU 函数，将立即拒绝编译并输出与 CPU 端完全一致的 `Tzd 运行时错误` 调用栈、文件名、行号与列指示符（`^--- 这里`）。

---

## 2. 宿主对象注入 (`gpu.inject`) 与静态 `Map` 批量返回

支持向 `gpu.<name>` 注入标量、数组、`Map`、纯数类实例及函数，在 JIT 与字节码 VM 模式下均可使用：

```tzdlang
gpu.inject("offset", 5.0);
gpu.inject("lut", [100.0, 200.0, 300.0, 400.0]);
gpu.inject("cfg", { "gain": 2.0, "bias": 1.0 });
gpu.inject("obj", pObj); // 支持访问 gpu.obj.field 与调用 gpu.obj.toString()
```

---

## 3. 设备端 `print` 与 GPU 回调 CPU 函数 (`gpu.call_cpu`)

- **设备端 `print` / `out` / `printf`**：自动通过 C++ 重载 `__tzd_print_val` 适配 `int`、`long long`、`float`、`double`、`bool` 及 `"i=" + toString(i)` 拼接。
- **GPU 调用 CPU 函数 (`gpu.call_cpu`)**：
  - `gpu.call_cpu("cpu_fn", arg0, ...)` 或 `gpu.call_cpu(cpu_fn, arg0, ...)`
  - `gpu.inject("alias", cpu_fn)` 后在 GPU 端直接调用 `gpu.alias(arg0, ...)`
  - 通过设备端无锁队列收集调用并在 `cudaDeviceSynchronize()` 后立即在 CPU 上下文中执行。

---

## 4. 零开销 GPU 断点调试与 `TZD_GPU_DEBUG`

- **无断点零损耗**：未启动调试器或当前 `@JitToGpu` 函数内未设置断点时，直接执行全速原生 `cuKernel`，没有任何额外参数与指令开销；当核函数或 `__device__` 辅助函数内部命中断点时，按需编译缓存调试变体，捕获 `_gpu_tid` 与当前线程局部变量并在 VS Code DAP 调试器中精确暂停。
- **调试遥测 (`TZD_GPU_DEBUG=1` 或 `launch.json` 中设置 `"gpuDebug": true`)**：输出生成的 CUDA 源码、启动维度、耗时（ms）、显存池计数及 CPU 回调追踪。

---

## 5. 多返回值与解构接收（CPU & GPU 通用）

全面支持 AST 解释器、字节码 VM、LLVM ORC JIT 与 `@JitToGpu`：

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

- `tzd_gpu_is_available()`、`tzd_gpu_set_debug(int)`、`tzd_gpu_get_debug()`
- `tzd_gpu_inject_double(...)`、`tzd_gpu_inject_double_array(...)`、`tzd_gpu_inject_object(...)`
- `tzd_gpu_compile(...)`、`tzd_gpu_get_cuda_source(...)`、`tzd_gpu_clear_pool()`、`tzd_gpu_reset()`
- C++20 封装类：`include/tzd/tzd.hpp` 中的 `tzd::GpuJit`。
