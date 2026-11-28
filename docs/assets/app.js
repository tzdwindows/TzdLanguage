/**
 * TzdLang Official Website — Interactive Engine (v0.3.0)
 * Smooth Scroll Reveal, Cross-Fade Tab Transitions, Workbench & Copy.
 */

(function () {
  "use strict";

  // -------------------------------------------------------------------------
  // 1. Lightweight TzdLang Syntax Highlighter (Warm Claude Palette)
  // -------------------------------------------------------------------------
  function escapeHtml(str) {
    return str
      .replace(/&/g, "&amp;")
      .replace(/</g, "&lt;")
      .replace(/>/g, "&gt;");
  }

  function highlightTzd(code) {
    const tokenRegex = /(\/\/[^\n]*|"(?:\\.|[^"\\])*"|@[A-Za-z_]\w*|\b(?:fun|class|extends|var|let|const|if|else|for|while|switch|case|default|break|continue|return|ret|new|this|super|true|false|null|import|try|catch|throw|gpu)\b|\b(?:int|float|double|f32|f64|bool|string|String|ptr|void|Map|Tensor)\b|\b\d+(?:\.\d+)?\b)/g;
    let out = "";
    let lastIndex = 0;
    let match;

    while ((match = tokenRegex.exec(code)) !== null) {
      if (match.index > lastIndex) {
        out += escapeHtml(code.slice(lastIndex, match.index));
      }
      const tok = match[0];
      if (tok.startsWith("//")) {
        out += `<span class="tok-com">${escapeHtml(tok)}</span>`;
      } else if (tok.startsWith('"')) {
        out += `<span class="tok-str">${escapeHtml(tok)}</span>`;
      } else if (tok.startsWith("@")) {
        out += `<span class="tok-ann">${escapeHtml(tok)}</span>`;
      } else if (/^(int|float|double|f32|f64|bool|string|String|ptr|void|Map|Tensor)$/.test(tok)) {
        out += `<span class="tok-type">${tok}</span>`;
      } else if (/^\d/.test(tok)) {
        out += `<span class="tok-num">${tok}</span>`;
      } else {
        out += `<span class="tok-kw">${tok}</span>`;
      }
      lastIndex = tokenRegex.lastIndex;
    }

    if (lastIndex < code.length) {
      out += escapeHtml(code.slice(lastIndex));
    }
    return out;
  }

  function triggerCrossFade(el) {
    if (!el) return;
    el.classList.remove("fade-swap");
    void el.offsetWidth; // restart CSS animation cleanly
    el.classList.add("fade-swap");
  }

  // -------------------------------------------------------------------------
  // 2. Fluid Scroll Reveal (IntersectionObserver)
  // -------------------------------------------------------------------------
  const revealEls = document.querySelectorAll("[data-reveal]");
  if ("IntersectionObserver" in window && revealEls.length > 0) {
    const io = new IntersectionObserver(
      (entries) => {
        entries.forEach((entry) => {
          if (entry.isIntersecting) {
            entry.target.classList.add("is-visible");
            io.unobserve(entry.target);
          }
        });
      },
      { threshold: 0.08, rootMargin: "0px 0px -30px 0px" }
    );
    revealEls.forEach((el) => io.observe(el));
  } else {
    revealEls.forEach((el) => el.classList.add("is-visible"));
  }

  // -------------------------------------------------------------------------
  // 3. Hero Showcase Data (v0.3.0 Core Capabilities)
  // -------------------------------------------------------------------------
  const SHOWCASES = {
    gpu_jit: {
      badge: "NVRTC PTX · CUDA 12.6",
      code: `@JitToGpu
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

    // 显式 CUDA <<<grid, block>>> 启动或自动分派
    var c = vector_fused<<<grid: 1, block: 64>>>(a, b);
    print("c[0]=" + toString(c[0]) + ", c[3]=" + toString(c[3]));
}`,
      output: `c[0]=12.0, c[3]=48.0`,
      note: "AST 在首次调用时经由 NVRTC 编译为 CUDA PTX 并缓存，通过 m_devPool 显存池与 ScalarSlot[64] 批量传参实现低延迟核函数调度。"
    },
    gpu_inject: {
      badge: "gpu.inject + gpu.call_cpu",
      code: `class GpuParams {
    var float gain;
    var float bias;
    GpuParams(g, b) { this.gain = g; this.bias = b; }
}

fun host_log(tag: String, val: f32) {
    print("[HOST] " + tag + " => " + toString(val));
}

@JitToGpu
fun apply_injected(gpu, x: f32[]) -> f32 {
    var i = gpu.global_id();
    var out = x[i] * gpu.obj.gain + gpu.obj.bias;
    if (i == 0) { gpu.call_cpu(host_log, "sample0", out); }
    return out;
}

fun main() {
    gpu.inject("obj", new GpuParams(3.0, 0.5));
    var res = apply_injected([1.0, 2.0, 3.0]);
    print("res[2]=" + toString(res[2]));
}`,
      output: `[HOST] sample0 => 3.5\nres[2]=9.5`,
      note: "支持注入标量、数组、Map 与 Class 实例，并在设备函数间自动透传 __TzdGpuInjCtx；gpu.call_cpu 基于无锁队列异步回调宿主 CPU 函数。"
    },
    multi_ret: {
      badge: "CPU & GPU Multi-Return",
      code: `fun min_max_sum(arr: f32[]) {
    var mn = arr[0]; var mx = arr[0]; var s = 0.0;
    for (var i = 0; i < arr.length(); i = i + 1) {
        if (arr[i] < mn) { mn = arr[i]; }
        if (arr[i] > mx) { mx = arr[i]; }
        s = s + arr[i];
    }
    ret (mn, mx, s);
}

@JitToGpu
fun polar_split(x: f32) {
    ret (gpu.math.sin(x), gpu.math.cos(x));
}

fun main() {
    (lo, hi, total) = min_max_sum([4.0, 1.5, 9.0, 2.5]);
    print("lo=" + toString(lo) + " hi=" + toString(hi) + " sum=" + toString(total));
}`,
      output: `lo=1.5 hi=9.0 sum=17.0`,
      note: "CPU 端以轻量多返回值元组传递，@JitToGpu 设备端自动生成结构体打包返回，接收端使用 (a, b, c) = fn(); 直接解构。"
    },
    libtorch: {
      badge: "LibTorch C++ Kernel",
      code: `import torch;

fun main() {
    var x = torch.tensor([[1.0, 2.0], [3.0, 4.0]], true);
    var w = torch.tensor([[0.5], [-1.0]], true);

    var y = torch.matmul(x, w);
    var loss = torch.sum(y * y);
    loss.backward();

    print("loss=" + toString(loss.item()));
    print("grad_w=" + toString(w.grad()));
}`,
      output: `loss=12.5\ngrad_w=[[ -8.0 ], [ -11.0 ]]`,
      note: "直接绑定 LibTorch 原生 C++ 张量算子与反向传播图，零 Python GIL 束缚，支持 CPU 与 CUDA 张量混合计算。"
    }
  };

  const showcaseCodeEl = document.getElementById("showcase-code");
  const showcaseOutputEl = document.getElementById("showcase-output");
  const showcaseBadgeEl = document.getElementById("showcase-badge");
  const showcaseNoteEl = document.getElementById("showcase-note");
  const showcaseTabs = document.querySelectorAll(".showcase-tab");
  const showcaseGlider = document.getElementById("showcase-glider");
  const showcaseCopyBtn = document.getElementById("showcase-copy-btn");

  let activeShowcaseKey = "gpu_jit";

  function moveGlider(glider, target) {
    if (!glider || !target) return;
    glider.style.width = `${target.offsetWidth}px`;
    glider.style.height = `${target.offsetHeight}px`;
    glider.style.transform = `translate3d(${target.offsetLeft}px, ${target.offsetTop}px, 0)`;
    glider.style.opacity = "1";
  }

  function renderShowcase(key, animate = true) {
    const data = SHOWCASES[key];
    if (!data) return;
    activeShowcaseKey = key;
    showcaseCodeEl.innerHTML = highlightTzd(data.code);
    showcaseOutputEl.textContent = data.output;
    showcaseBadgeEl.textContent = data.badge;
    showcaseNoteEl.textContent = data.note;

    if (animate) {
      triggerCrossFade(showcaseCodeEl);
      triggerCrossFade(showcaseOutputEl);
      triggerCrossFade(showcaseNoteEl);
    }

    let activeBtn = null;
    showcaseTabs.forEach((btn) => {
      const isMatch = btn.dataset.showcase === key;
      btn.classList.toggle("active", isMatch);
      btn.setAttribute("aria-selected", String(isMatch));
      if (isMatch) activeBtn = btn;
    });
    moveGlider(showcaseGlider, activeBtn);
  }

  showcaseTabs.forEach((btn) => {
    btn.addEventListener("click", () => renderShowcase(btn.dataset.showcase, true));
  });

  if (showcaseCopyBtn) {
    showcaseCopyBtn.addEventListener("click", () => {
      const data = SHOWCASES[activeShowcaseKey];
      if (!data) return;
      copyText(data.code, showcaseCopyBtn.querySelector("span"), "复制代码");
    });
  }

  // -------------------------------------------------------------------------
  // 4. Syntax Workbench Data
  // -------------------------------------------------------------------------
  const WORKBENCH = {
    variables: {
      title: "变量声明与混合类型系统",
      desc: "兼容 C 风格强类型声明、var 动态类型推断以及冒号类型标注，支持零装箱原语优化。",
      rule: "语法提示：局部语句使用 var / 显式类型；let / const 保留用于类成员字段声明。",
      code: `int count = 42;
var name = "TzdLang";
ratio : float = 0.875;

var scores = [98, 95, 100];
bool active = true;

if (active) {
    print(name + " v0.3.0 · score=" + toString(scores[0]));
}`
    },
    control: {
      title: "控制流与循环结构",
      desc: "提供完整的 if-else、while、for 以及高效的 switch-case 模式分支。",
      rule: "最佳实践：热循环内优先使用原生数值变量，LLVM JIT 将自动触发循环向量化与常量折叠。",
      code: `var sum = 0;
for (var i = 0; i < 1000; i = i + 1) {
    if (i % 2 == 0) {
        sum = sum + i;
    }
}

var status = 200;
switch (status) {
    case 200: print("OK"); break;
    case 404: print("Not Found"); break;
    default:  print("Code: " + toString(status));
}`
    },
    multiret: {
      title: "多返回值 ret (...) 与元组解构",
      desc: "用 ret (v1, v2, ...) 一次返回多个结果，并在调用处直接通过 (a, b, ...) = ... 解构赋值。",
      rule: "v0.3.0 特性：CPU 函数与 @JitToGpu 设备函数均已原生支持多返回值解构。",
      code: `fun div_mod(a: int, b: int) {
    ret (a / b, a % b);
}

fun main() {
    (q, r) = div_mod(29, 5);
    print("quotient=" + toString(q) + ", rem=" + toString(r));
}`
    },
    oop: {
      title: "面向对象 Class 与继承多态",
      desc: "支持单继承、构造函数、super 调用与虚方法分派，结合 DPC 压缩显著降低对象内存占用。",
      rule: "内存优化：TzdValue DPC 引擎将对象头与标量字段紧凑打包，空闲字段零浪费。",
      code: `class Shape {
    var String name;
    Shape(n) { this.name = n; }
    fun area() -> float { return 0.0; }
}

class Circle extends Shape {
    var float r;
    Circle(r) {
        super("Circle");
        this.r = r;
    }
    fun area() -> float { return 3.14159 * this.r * this.r; }
}`
    },
    threads: {
      title: "原生多线程并发 Thread",
      desc: "基于操作系统原生线程与 SATB 并发安全点，实现真正的多核并行计算。",
      rule: "并发提示：结合 Hardware.logicalCores() 与 Benchmark.nanoTime() 可轻松构建多核任务池。",
      code: `import Thread;
import Benchmark;

fun main() {
    var t0 = Benchmark.nanoTime();
    var worker = Thread.spawn(fun() {
        print("Running in native OS thread!");
    });
    worker.join();
    print("Elapsed ns: " + toString(Benchmark.nanoTime() - t0));
}`
    },
    gpujit: {
      title: "@JitToGpu CUDA 核函数与调试",
      desc: "编写普通 Tzd 函数即可由 NVRTC 实时编译为 CUDA PTX，并支持断点调试与错误行号精确定位。",
      rule: "隔离规范：@JitToGpu 内禁止直接调用未标注的 CPU 函数或非内建对象方法，违例时编译期直接报错。",
      code: `@JitToGpu
fun trig_batch(gpu, angles: f32[]) -> Map {
    var i = gpu.global_id();
    var a = angles[i];
    return {
        "sin": gpu.math.sin(a),
        "cos": gpu.math.cos(a)
    };
}

fun main() {
    var res = trig_batch<<<grid: 1, block: 32>>>([0.0, 1.5707963]);
    print("sin[1]=" + toString(res["sin"][1]));
}`
    },
    torch: {
      title: "LibTorch 原生张量与反向传播",
      desc: "直接调用 LibTorch C++ 内核进行矩阵运算、自动求导与 GPU 神经网络训练。",
      rule: "发行版说明：安装 TzdTools_Setup_v0.3.0.exe 即可开箱使用完整 CUDA 12.6 + LibTorch GPU 加速。",
      code: `import torch;

fun main() {
    var a = torch.randn([64, 128]).cuda();
    var b = torch.randn([128, 32]).cuda();
    var c = torch.matmul(a, b);
    print("Tensor shape=" + toString(c.shape()));
}`
    }
  };

  const wbTitleEl = document.getElementById("wb-title");
  const wbDescEl = document.getElementById("wb-desc");
  const wbCodeEl = document.getElementById("wb-code");
  const wbRuleEl = document.getElementById("wb-rule");
  const wbItems = document.querySelectorAll(".wb-item");
  const wbGlider = document.getElementById("wb-glider");
  const wbCopyBtn = document.getElementById("wb-copy-btn");

  let activeWbKey = "variables";

  function renderWorkbench(key, animate = true) {
    const data = WORKBENCH[key];
    if (!data) return;
    activeWbKey = key;
    wbTitleEl.textContent = data.title;
    wbDescEl.textContent = data.desc;
    wbCodeEl.innerHTML = highlightTzd(data.code);
    wbRuleEl.textContent = data.rule;

    if (animate) {
      triggerCrossFade(wbTitleEl);
      triggerCrossFade(wbDescEl);
      triggerCrossFade(wbCodeEl);
      triggerCrossFade(wbRuleEl);
    }

    let activeBtn = null;
    wbItems.forEach((btn) => {
      const isMatch = btn.dataset.wb === key;
      btn.classList.toggle("active", isMatch);
      if (isMatch) activeBtn = btn;
    });
    moveGlider(wbGlider, activeBtn);
  }

  window.addEventListener("resize", () => {
    moveGlider(showcaseGlider, document.querySelector(".showcase-tab.active"));
    moveGlider(wbGlider, document.querySelector(".wb-item.active"));
  }, { passive: true });

  wbItems.forEach((btn) => {
    btn.addEventListener("click", () => renderWorkbench(btn.dataset.wb, true));
  });

  if (wbCopyBtn) {
    wbCopyBtn.addEventListener("click", () => {
      const data = WORKBENCH[activeWbKey];
      if (!data) return;
      copyText(data.code, wbCopyBtn, "复制示例");
    });
  }

  // Highlight inline split-visual snippets too
  document.querySelectorAll("[data-highlight]").forEach((el) => {
    el.innerHTML = highlightTzd(el.textContent.trim());
  });

  // -------------------------------------------------------------------------
  // 5. Copy Helper & Mobile Drawer
  // -------------------------------------------------------------------------
  function copyText(text, labelEl, defaultText) {
    if (!navigator.clipboard) return;
    navigator.clipboard.writeText(text).then(() => {
      if (labelEl) {
        labelEl.textContent = "已复制 ✓";
        setTimeout(() => {
          labelEl.textContent = defaultText;
        }, 1600);
      }
    });
  }

  const mobileBtn = document.getElementById("mobile-menu-btn");
  const mobileDrawer = document.getElementById("mobile-drawer");
  if (mobileBtn && mobileDrawer) {
    mobileBtn.addEventListener("click", () => {
      mobileDrawer.classList.toggle("open");
    });
    mobileDrawer.querySelectorAll("a").forEach((link) => {
      link.addEventListener("click", () => mobileDrawer.classList.remove("open"));
    });
  }

  renderShowcase("gpu_jit", false);
  renderWorkbench("variables", false);
})();
