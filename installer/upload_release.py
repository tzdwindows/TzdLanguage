# -*- coding: utf-8 -*-
"""
upload_release.py
Automated GitHub Release creation and Asset Upload for TzdTools v0.2.9
"""

import os
import sys
import json
import subprocess
import urllib.request
import urllib.parse
import urllib.error

TAG = "v0.3.0"
RELEASE_NAME = "TzdTools v0.3.0 - @JitToGpu CUDA/NVRTC JIT 编译、GPU 调试断点、多返回值解构与 VS Code 智能感知全面升级"
REPO_OWNER = "tzdwindows"
REPO_NAME = "TzdLanguage"
PROXY_CANDIDATES = [
    "http://127.0.0.1:10808",
    "http://127.0.0.1:7897",
    "http://127.0.0.1:7890",
]

REPO_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# Check proxy availability
def find_available_proxy():
    import socket
    for p in PROXY_CANDIDATES:
        try:
            parsed = urllib.parse.urlparse(p)
            with socket.create_connection((parsed.hostname, parsed.port), timeout=1.0):
                return p
        except Exception:
            continue
    return None

detected_proxy = find_available_proxy()
if detected_proxy:
    print(f"  -> Using proxy {detected_proxy}")
    proxy_handler = urllib.request.ProxyHandler({'http': detected_proxy, 'https': detected_proxy})
    opener = urllib.request.build_opener(proxy_handler)
    urllib.request.install_opener(opener)
else:
    print("  -> Direct connection (proxy not detected)")

# 1. Get Token from Git Credential Manager
print("[1/4] Retrieving GitHub credentials from git-credential-manager...")
proc = subprocess.run(
    ["git", "credential-manager", "get"],
    input=b"protocol=https\nhost=github.com\n\n",
    capture_output=True,
    check=True
)
lines = proc.stdout.decode("utf-8").splitlines()
token = None
for line in lines:
    if line.startswith("password="):
        token = line[len("password="):].strip()
        break

if not token:
    print("Error: Could not retrieve token from git-credential-manager", file=sys.stderr)
    sys.exit(1)
print(f"  -> Token retrieved successfully for {REPO_OWNER}")

headers = {
    "Authorization": f"Bearer {token}",
    "Accept": "application/vnd.github+json",
    "User-Agent": "TzdTools-Release-Uploader"
}

# 2. Find or Create Release
print(f"[2/4] Checking or creating GitHub Release for {TAG}...")
get_url = f"https://api.github.com/repos/{REPO_OWNER}/{REPO_NAME}/releases/tags/{TAG}"
release = None

try:
    req = urllib.request.Request(get_url, headers=headers)
    with urllib.request.urlopen(req) as resp:
        release = json.loads(resp.read().decode("utf-8"))
        print(f"  -> Found existing release ID: {release['id']}")
except urllib.error.HTTPError as e:
    if e.code == 404:
        print(f"  -> Release {TAG} does not exist yet. Creating...")
        create_url = f"https://api.github.com/repos/{REPO_OWNER}/{REPO_NAME}/releases"
        body_text = """## 🚀 TzdTools v0.3.0 发布说明

### 💎 核心亮点

1. **`@JitToGpu` CUDA/NVRTC GPU JIT 编译引擎**：
   - 原生支持 `@JitToGpu` 注解，将 Tzd 函数实时编译为 CUDA PTX 并通过 `<<<grid: G, block: B>>>` 或自动调度在 GPU 上并行执行
   - 支持 GPU 端调用其他 `@JitToGpu` 设备函数、`gpu.math.*` 数学库、循环与分支控制、批量 `Map` 返回
   - 支持 `gpu.inject` 注入标量、数组、`Map` 与 `Class` 实例（基于延迟编译 `GpuDeferredCompileException` 与 `__TzdGpuInjCtx` 跨函数透传）
   - 支持 `gpu.call_cpu`（基于无锁 Device-to-Host 队列异步回调宿主 CPU 函数）及设备端 `print` 输出
   - 严格 GPU 隔离与 CPU 风格异常堆栈：编译期拒绝非法 CPU 调用/对象方法，并输出带源行列号的 `TzdRuntimeException` 堆栈
   - 性能优化：`m_devPool` 显存池复用、`ScalarSlot[64]` 批量传参及 `thread_local` staging 缓冲区

2. **零开销 GPU 断点调试 (`debugCuKernel`)**：
   - 调试器全面支持 `@JitToGpu` 内核断点命中与线程寄存器/局部变量状态检查
   - 无断点时零额外开销，不影响 GPU 核函数正常执行速度

3. **多返回值与元组解构语法（CPU & GPU 双端支持）**：
   - 新增 `ret (a, b, c);` 多返回值写法与 `(x, y, z) = fn();` 接收端直接解构语法
   - CPU 端与 `@JitToGpu` GPU 端全面打通

4. **C/C++ SDK GPU 扩展 API (`tzd_gpu_*`)**：
   - `tzd.h` / `tzd.hpp` 新增 `tzd_gpu_*` 原生接口与 `GpuContext` RAII 封装，方便宿主程序直接集成 GPU JIT 能力

5. **VS Code 官方插件 `tzdlang-0.3.0.vsix` 全面重构升级**：
   - 完整支持 `@JitToGpu`、`<<<grid, block>>>`、多返回值等全部新语法高亮
   - 升级 IDEA 级别上下文感知 LSP 引擎、本地函数文档悬浮系统与智能代码补全
   - 升级 DAP 调试器协议，支持 CPU/GPU 联合断点调试

---

### 📦 资产列表 (Release Assets)
- **TzdTools_Setup_v0.3.0.exe**：包含全套 CUDA 12.6 运行库、LibTorch GPU 运行时、编译器的 Windows 完整安装包 (~1.4 GB)
- **TzdTools_Setup_v0.3.0_CPU.exe**：轻量级 CPU 纯享版 Windows 安装包 (~80 MB)
- **TzdSDK-v0.3.0-windows-x64.zip**：面向 C/C++ 及 Java 开发者的高性能轻量 SDK (头文件、`tzd.lib`、`tzd.dll`、`tzd-java-sdk.jar`)
- **tzdlang-0.3.0.vsix**：VS Code 官方语言扩展（语法高亮、LSP 智能感知、DAP 调试器）
"""
        payload = json.dumps({
            "tag_name": TAG,
            "target_commitish": "master",
            "name": RELEASE_NAME,
            "body": body_text,
            "draft": False,
            "prerelease": False
        }).encode("utf-8")
        req = urllib.request.Request(create_url, data=payload, headers={**headers, "Content-Type": "application/json; charset=utf-8"})
        with urllib.request.urlopen(req) as resp:
            release = json.loads(resp.read().decode("utf-8"))
            print(f"  -> Created release ID: {release['id']}")
    else:
        raise

# 3. Upload Assets
release_id = release["id"]
upload_base_url = f"https://uploads.github.com/repos/{REPO_OWNER}/{REPO_NAME}/releases/{release_id}/assets"
existing_assets = {a["name"]: a for a in release.get("assets", [])}

assets = [
    {
        "name": "tzdlang-0.3.0.vsix",
        "path": os.path.join(REPO_ROOT, "dist", "tzdlang-0.3.0.vsix"),
        "type": "application/octet-stream"
    },
    {
        "name": "TzdSDK-v0.3.0-windows-x64.zip",
        "path": os.path.join(REPO_ROOT, "dist", "TzdSDK-v0.3.0-windows-x64.zip"),
        "type": "application/zip"
    },
    {
        "name": "TzdTools_Setup_v0.3.0.exe",
        "path": os.path.join(REPO_ROOT, "dist", "TzdTools_Setup_v0.3.0.exe"),
        "type": "application/vnd.microsoft.portable-executable"
    },
    {
        "name": "TzdTools_Setup_v0.3.0_CPU.exe",
        "path": os.path.join(REPO_ROOT, "dist", "TzdTools_Setup_v0.3.0_CPU.exe"),
        "type": "application/vnd.microsoft.portable-executable"
    }
]

print(f"[3/4] Uploading {len(assets)} release assets...")
for item in assets:
    name = item["name"]
    path = item["path"]
    mime = item["type"]

    if not os.path.isfile(path):
        print(f"  Warning: {path} not found, skipping.")
        continue

    file_size = os.path.getsize(path)
    size_mb = file_size / (1024 * 1024)

    # If already exists and complete, skip
    if name in existing_assets:
        ea = existing_assets[name]
        if ea.get("size") == file_size and ea.get("state") == "uploaded":
            print(f"  Asset {name} already uploaded ({size_mb:.2f} MB), skipping.")
            continue
        asset_id = ea["id"]
        print(f"  Deleting incomplete/previous asset ID {asset_id} for {name}...")
        del_url = f"https://api.github.com/repos/{REPO_OWNER}/{REPO_NAME}/releases/assets/{asset_id}"
        del_req = urllib.request.Request(del_url, headers=headers, method="DELETE")
        try:
            with urllib.request.urlopen(del_req) as resp:
                pass
        except Exception as e:
            print(f"    Delete error (ignored): {e}")

    print(f"  Uploading {name} ({size_mb:.2f} MB)...")

    # Use curl.exe for reliable streaming upload of large binaries
    upload_url = f"{upload_base_url}?name={urllib.parse.quote(name)}"
    curl_cmd = [
        "curl.exe",
        "-X", "POST",
        "-H", f"Authorization: Bearer {token}",
        "-H", f"Content-Type: {mime}",
        "-H", "Accept: application/vnd.github+json",
        "--data-binary", f"@{path}"
    ]
    if detected_proxy:
        curl_cmd.extend(["-x", detected_proxy])
    curl_cmd.extend(["--retry", "3", "--retry-delay", "5", "--progress-bar", upload_url])
    subprocess.run(curl_cmd, check=True)
    print(f"    -> Successfully uploaded {name}")

print("============================================================")
print(f"[4/4] Release {TAG} published successfully!")
print(f"URL: {release['html_url']}")
print("============================================================")
