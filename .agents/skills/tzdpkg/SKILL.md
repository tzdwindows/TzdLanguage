---
name: tzdpkg
description: Guide for creating, building, packing, installing, and managing TzdLanguage packages (.tzdpkg) with tzdpkg.exe, including pure .tzd libraries and native C++ DLL extensions with automatic JIT + ANTLR4 caching.
---

# Creating & Managing TzdLanguage Packages (`tzdpkg`)

`tzdpkg` (`x64/Release/tzdpkg.exe` or `dist/bin/tzdpkg.exe`) is the package manager for TzdLanguage. It packages `.tzd` modules, assets, and Windows native `.dll` extensions into compressed, SHA-256 verified `.tzdpkg` archives, installs them into `tzd_packages/<name>/`, and automatically warms up LLVM JIT + ANTLR4-bypass `.tzdjit` caches.

---

## 1. CLI Commands Reference

| Command | Description |
| :--- | :--- |
| `tzdpkg init [name] [--native]` | Scaffold a new package (`tzdpkg.json`, `src/<name>.tzd`, and `native/` C++ template if `--native`). |
| `tzdpkg add-native [dir] <lib1> [...] [--platform win\|linux\|macos]` | Copy one or more `.dll`/`.so`/`.dylib` dependencies into `native/` and register them in `tzdpkg.json` (alias: `add-dll`). |
| `tzdpkg pack [dir] [-o out.tzdpkg]` | Compress project into `<name>-<version>.tzdpkg` with zlib + SHA-256 checksum. |
| `tzdpkg install <pkg.tzdpkg\|dir> [--force] [--no-cache]` | Verify, extract to `tzd_packages/<name>/`, register `native/*.dll`, and auto-cache `.tzd` modules. |
| `tzdpkg uninstall <name>` | Remove an installed package from `tzd_packages/`. |
| `tzdpkg list` | List installed packages, versions, native DLL counts, and entrypoints. |
| `tzdpkg info <pkg.tzdpkg\|name>` | Inspect a `.tzdpkg` archive (manifest, SHA-256, file entries) or installed package. |
| `tzdpkg cache [name]` | Re-warm JIT + ANTLR4-bypass `.tzdjit` cache for one or all installed packages. |

---

## 2. Package Directory Structure

```text
my_pkg/
├── tzdpkg.json              # Package manifest (required)
├── src/
│   ├── my_pkg.tzd           # Default entrypoint (import "my_pkg";)
│   └── helpers.tzd          # Additional submodules (import "my_pkg/src/helpers.tzd";)
└── native/                  # Optional x64 native DLLs
    ├── my_pkg_native.cpp    # C++ source (ignored or included as asset)
    └── my_pkg_native.dll    # Compiled x64 DLL (auto-registered on install)
```

> [!NOTE]
> Package names may contain only ASCII letters, digits, `_`, and `-`.
> During `tzdpkg pack`, `.git/`, `jit_cache/`, `tzd_packages/`, `build/`, and `*.tzdpkg` are automatically excluded.

---

## 3. `tzdpkg.json` Manifest Format

```json
{
  "name": "my_pkg",
  "version": "1.0.0",
  "description": "My TzdLanguage package",
  "author": "TzdDeveloper",
  "entry": "src/my_pkg.tzd",
  "native_dlls": ["native/my_pkg_native.dll"],
  "native": {
    "windows": ["native/win64/my_pkg_native.dll"],
    "linux": ["native/linux/libmy_pkg_native.so"],
    "macos": ["native/macos/libmy_pkg_native.dylib"]
  },
  "cache_targets": []
}
```

- `name` *(required)*: Package identifier used for `tzd_packages/<name>/` and `import "<name>";` (ASCII letters, digits, `_`, `-`).
- `version`: Semantic version string (default `"1.0.0"`).
- `description`: Human-readable package summary.
- `author`: Author or organization name.
- `entry`: Entrypoint `.tzd` relative path (default `"src/main.tzd"` or `"src/<name>.tzd"`).
- `native_dlls`: Legacy flat list of native library paths (kept for compatibility).
- `native`: Platform-specific native library paths (`"windows"` / `"win"`, `"linux"`, `"macos"` / `"darwin"`). Also supports flat keys `"native_win"`, `"native_linux"`, `"native_macos"`. On `tzdpkg install`, the matching platform's libraries are automatically staged into `tzd_packages/<name>/native/`.
- `cache_targets`: Optional list of `.tzd` files to pre-compile during `tzdpkg install`. When empty, `tzdpkg` caches `entry` (which transitively caches any `import`ed submodules), or all `.tzd` files if `entry` is missing.

---

## 4. Creating a Pure Tzd Package

```powershell
# 1. Scaffold project
.\x64\Release\tzdpkg.exe init my_utils

# 2. Edit my_utils\src\my_utils.tzd
# 3. Pack into my_utils-1.0.0.tzdpkg
.\x64\Release\tzdpkg.exe pack my_utils -o my_utils-1.0.0.tzdpkg

# 4. Install & auto-cache
.\x64\Release\tzdpkg.exe install my_utils-1.0.0.tzdpkg
```

Use it from any `.tzd` script:
```tzd
import "my_utils";
print(hello());
```

---

## 5. Creating a Native C++ DLL Package (`--native`)

### Step 1: Scaffold with `--native`
```powershell
.\x64\Release\tzdpkg.exe init fast_math --native
```
This creates:
- `fast_math/tzdpkg.json`
- `fast_math/src/fast_math.tzd`
- `fast_math/native/fast_math_native.cpp`

### Step 2: Export C Functions & Optional `Load_TzdNative` Hook (x64)
Functions must use C linkage and `__declspec(dllexport)`. You can also export `Load_TzdNative` (analogous to Java `JNI_OnLoad`), which the Tzd runtime automatically discovers and invokes once when the library is loaded into memory, passing the active `tzd_context_t*`, `tzd_env_t` (TNI function table), and `void* reserved`:
```cpp
#include "tzd/tzd_tni.h"

extern "C" __declspec(dllexport) int Load_TzdNative(
    tzd_context_t* ctx, tzd_env_t env, void* reserved) {
    // Initialize native state, find classes, or call env->RegisterNatives(...)
    // Return >= 0 on success, or < 0 to abort loading with a runtime error.
    return 0;
}

extern "C" __declspec(dllexport) double tzd_native_add(double a, double b) {
    return a + b;
}
```

Compile as an **x64** DLL using MSVC (`vcvars64.bat`, passing `/I<tzd_root>\include` if including `tzd/tzd_tni.h`):
```powershell
cmd /c "`"D:\vs\VC\Auxiliary\Build\vcvars64.bat`" >nul && cl /nologo /LD /O2 /Iinclude fast_math\native\fast_math_native.cpp /Fe:fast_math\native\fast_math_native.dll"
```

### Step 2b: Add Multiple DLL / Native Dependencies (Optional)
If your package depends on multiple native libraries (for example `fast_math_native.dll` plus third-party runtime DLLs like `sqlite3.dll` or `zlib1.dll`):
```powershell
.\x64\Release\tzdpkg.exe add-native fast_math path\to\sqlite3.dll path\to\zlib1.dll
```
This copies every library into `fast_math/native/` and appends them to `native.windows` + `native_dlls` (or `native.linux` / `native.macos` for `.so` / `.dylib`) in `tzdpkg.json`. On `tzdpkg install`, all libraries are staged together in `tzd_packages/<name>/native/` so `LoadLibraryExW(..., LOAD_WITH_ALTERED_SEARCH_PATH)` resolves transitive dependencies automatically.

### Step 3: Bind in `.tzd` Inside `module` with Cross-Platform `native fun`
> [!IMPORTANT]
> 1. Always place `native fun` declarations inside `module <pkg> { ... }` (or inside a `class` within `module <pkg> { ... }`) so native bindings do not pollute the global scope.
> 2. `native fun` attributes MUST use **parentheses `(...)`**, NOT square brackets `[...]`, and terminate with `;`:
>    `native fun <name>(<params>) -> <retType> (<attr1>=<val1>, ...);`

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

Use the packaged module from another script via `import "<pkg>" from <module>;` (optionally `to cache` to enable JIT caching):
```tzd
import "fast_math" from fast_math;

fun main() {
    print(add_one(41.0));
}
```

- **Platform Library Selection**: The runtime automatically picks the right library attribute for the host OS:
  - Windows: `dll_win` → `win` → `windows` → `dll`
  - Linux: `dll_linux` → `linux` → `so` → `dll`
  - macOS: `dll_macos` → `macos` → `dylib` → `dll`
- The Tzd runtime automatically searches `native/` inside installed `tzd_packages/<name>/native/` and next to the importing `.tzd` script.
- `fun`: Exact exported C symbol name in the shared library.
- `prototype=1`: Enables TzdFFIAdapter automatic type marshaling based on `type="..."` (comma-separated C/Tzd argument types, e.g. `"double,double"`, `"int,string"`, `"ptr,int"`).
- Return type: Specified via `-> double` (or `-> int`, `-> bool`, `-> string`, `-> void`, `-> ptr`).

### Step 4: Pack, Install, and Test
```powershell
.\x64\Release\tzdpkg.exe pack fast_math -o fast_math-1.0.0.tzdpkg
.\x64\Release\tzdpkg.exe install fast_math-1.0.0.tzdpkg
```
`tzdpkg install` automatically:
1. Verifies the `.tzdpkg` SHA-256 checksum.
2. Extracts files into `tzd_packages/fast_math/` and indexes `.dll` files into `tzd_packages/fast_math/native/`.
3. Compiles and caches the `.tzd` entrypoint into `jit_cache/*.tzdjit` (HMAC-SHA256 + DPAPI signed, with ANTLR4-bypass metadata when eligible).

---

## 6. Common Pitfalls to Avoid

1. **Wrong `native fun` bracket syntax**:
   - ❌ `native fun foo(double x) -> double [dll="a.dll", ...];`
   - ✅ `native fun foo(double x) -> double (dll="a.dll", ...);`
2. **32-bit vs 64-bit DLL mismatch**:
   - `TzdTools.exe` and `tzd.dll` are **x64**; always compile native package DLLs for **x64** (`vcvars64.bat`), otherwise `LoadLibrary` will fail.
3. **Missing `extern "C"`**:
   - Without `extern "C"`, MSVC mangles C++ symbol names and `GetProcAddress` will fail to find `fun="..."`.
4. **Circular or duplicate class names across packages**:
   - Wrap package classes/functions in `module <pkg> { ... }` when publishing larger libraries so symbols stay cleanly scoped.
