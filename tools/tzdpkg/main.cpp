#include "TzdPkgArchive.h"
#include "TzdProgressBar.h"
#include "tzd.h"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace fs = std::filesystem;

namespace {

void enableVtConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD mode = 0;
        if (GetConsoleMode(hOut, &mode)) {
            SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
        }
    }
#endif
}

fs::path getExeDir() {
#ifdef _WIN32
    wchar_t buf[MAX_PATH] = {0};
    if (GetModuleFileNameW(nullptr, buf, MAX_PATH)) {
        return fs::path(buf).parent_path();
    }
#endif
    return fs::current_path();
}

fs::path getPackagesRoot() {
    std::error_code ec;
    fs::path cwdPkgs = fs::current_path(ec) / "tzd_packages";
    if (fs::exists(fs::current_path(ec) / "stdlib", ec) || fs::exists(cwdPkgs, ec)) {
        return cwdPkgs;
    }
    fs::path exeDir = getExeDir();
    if (fs::exists(exeDir / "stdlib", ec) || fs::exists(exeDir / "tzd.dll", ec)) {
        return exeDir / "tzd_packages";
    }
    return cwdPkgs;
}

void printBanner() {
    std::cout
        << "\n"
        << "\033[90m  ╭──────────────────────────────────────────────────────────────╮\033[0m\n"
        << "\033[90m  │\033[96m  tzdpkg\033[0m \033[90m·\033[1;97m TzdLanguage 包管理器\033[0m  \033[90m(.tzdpkg · Native DLL · JIT)\033[90m │\033[0m\n"
        << "\033[90m  ╰──────────────────────────────────────────────────────────────╯\033[0m\n";
}

void printHelp() {
    printBanner();
    std::cout
        << "  \033[96m用法:\033[0m\n"
        << "    tzdpkg init [name] [--native]          创建新包脚手架 (tzdpkg.json + src/)\n"
        << "    tzdpkg add-native [dir] <lib1> [...]   添加一个或多个原生 DLL/SO/DYLIB 依赖\n"
        << "           [--platform win|linux|macos]\n"
        << "    tzdpkg pack [dir] [-o out.tzdpkg]      打包为压缩校验的 .tzdpkg 包文件\n"
        << "    tzdpkg install <pkg.tzdpkg|dir> [opts] 安装包并自动执行 JIT + ANTLR4 缓存\n"
        << "           [--force] [--no-cache]\n"
        << "    tzdpkg uninstall <name>                卸载已安装的本地包\n"
        << "    tzdpkg list                            列出所有已安装包及其 Native/缓存状态\n"
        << "    tzdpkg info <pkg.tzdpkg|name>          查看包清单、文件列表、DLL 与 SHA-256\n"
        << "    tzdpkg cache [name]                    为指定包或全部已安装包预热 JIT 缓存\n"
        << "    tzdpkg --help                          显示此帮助信息\n\n";
}

TzdProgressBar* g_activeBar = nullptr;
void archiveProgressCb(size_t cur, size_t total, const std::string& item) {
    if (g_activeBar) {
        g_activeBar->setTotal(total);
        g_activeBar->update(cur, item);
    }
}

bool warmupPackageJitCache(const fs::path& pkgDir, const tzdpkg::PackageManifest& manifest, size_t& outCached, size_t& outFailed) {
    outCached = 0;
    outFailed = 0;
    std::error_code ec;

    std::vector<fs::path> targets;
    if (!manifest.cacheTargets.empty()) {
        for (const auto& rel : manifest.cacheTargets) {
            fs::path p = pkgDir / fs::path(rel);
            if (fs::exists(p, ec)) targets.push_back(p);
        }
    } else {
        fs::path entryPath = pkgDir / fs::path(manifest.entry);
        if (fs::exists(entryPath, ec)) {
            targets.push_back(entryPath);
        } else {
            for (auto it = fs::recursive_directory_iterator(pkgDir, ec);
                 !ec && it != fs::recursive_directory_iterator(); ++it) {
                if (it->is_regular_file(ec) && it->path().extension() == ".tzd") {
                    targets.push_back(it->path());
                }
            }
            std::sort(targets.begin(), targets.end());
        }
    }

    if (targets.empty()) return true;

    tzd_set_jit_enabled(1);
    tzd_set_opt_level(3);
    tzd_set_silent_mode(1);

    TzdProgressBar bar(targets.size(), "JIT 缓存", 28, "emerald");
    for (size_t i = 0; i < targets.size(); ++i) {
        std::string rel = fs::relative(targets[i], pkgDir, ec).generic_string();
        if (rel.empty()) rel = targets[i].filename().string();
        bar.update(i, rel);

        tzd_context_t* ctx = tzd_create_context();
        if (!ctx) {
            ++outFailed;
            continue;
        }
        tzd_context_add_include_path(ctx, pkgDir.string().c_str());
        tzd_context_add_include_path(ctx, getPackagesRoot().string().c_str());

        // Suppress script stdout during warmup
        std::ostringstream sink;
        std::streambuf* oldCout = std::cout.rdbuf(sink.rdbuf());
        int rc = tzd_eval_file(ctx, fs::absolute(targets[i]).string().c_str());
        std::cout.rdbuf(oldCout);

        if (rc == TZD_OK) {
            ++outCached;
        } else {
            ++outFailed;
        }
        tzd_destroy_context(ctx);
        bar.update(i + 1, rel);
    }

    std::ostringstream msg;
    msg << "缓存完成 · 成功 " << outCached << " · 失败 " << outFailed;
    if (outFailed == 0) bar.finish(msg.str());
    else bar.fail(msg.str());
    return outFailed == 0;
}

int cmdInit(const std::vector<std::string>& args) {
    std::string name;
    bool withNative = false;
    for (const auto& a : args) {
        if (a == "--native" || a == "-n") withNative = true;
        else if (name.empty() && a[0] != '-') name = a;
    }
    if (name.empty()) {
        name = fs::current_path().filename().string();
        if (name.empty()) name = "mypkg";
    }

    std::error_code ec;
    fs::path root = fs::current_path() / name;
    if (fs::exists(fs::current_path() / "tzdpkg.json", ec)) {
        std::cerr << "  \033[91m[ERR]\033[0m 当前目录已存在 tzdpkg.json\n";
        return 1;
    }
    fs::create_directories(root / "src", ec);
    if (withNative) fs::create_directories(root / "native", ec);

    tzdpkg::PackageManifest m;
    m.name = name;
    m.version = "1.0.0";
    m.description = "A TzdLanguage package";
    m.author = "TzdDeveloper";
    m.entry = "src/" + name + ".tzd";
    if (withNative) {
        m.nativeDlls.push_back("native/" + name + "_native.dll");
        m.nativeWin.push_back("native/" + name + "_native.dll");
        m.nativeLinux.push_back("native/lib" + name + "_native.so");
        m.nativeMacos.push_back("native/lib" + name + "_native.dylib");
    }

    {
        std::ofstream mf(root / "tzdpkg.json", std::ios::trunc);
        mf << tzdpkg::serializeManifestJson(m);
    }
    {
        std::ofstream sf(root / "src" / (name + ".tzd"), std::ios::trunc);
        sf << "// " << name << " package entrypoint\n"
           << "module " << name << " {\n";
        if (withNative) {
            sf << "    native fun native_add(double a, double b) -> double (\n"
               << "        dll_win=\"" << name << "_native.dll\",\n"
               << "        dll_linux=\"lib" << name << "_native.so\",\n"
               << "        dll_macos=\"lib" << name << "_native.dylib\",\n"
               << "        fun=\"tzd_native_add\",\n"
               << "        prototype=1,\n"
               << "        type=\"double,double\"\n"
               << "    );\n\n";
        }
        sf << "    fun hello() -> string {\n"
           << "        ret \"Hello from " << name << "!\";\n"
           << "    }\n"
           << "}\n";
    }
    if (withNative) {
        std::ofstream cf(root / "native" / (name + "_native.cpp"), std::ios::trunc);
        cf << "// Build with: cl /LD /O2 /I<tzd_root>\\include " << name << "_native.cpp /Fe:" << name << "_native.dll\n"
           << "#if defined(__has_include) && __has_include(\"tzd/tzd_tni.h\")\n"
           << "#include \"tzd/tzd_tni.h\"\n"
           << "#else\n"
           << "typedef struct tzd_context tzd_context_t;\n"
           << "typedef const struct tzd_native_interface_s* tzd_env_t;\n"
           << "#endif\n\n"
           << "// Optional JNI_OnLoad-style hook invoked once when the DLL is loaded\n"
           << "extern \"C\" __declspec(dllexport) int Load_TzdNative(tzd_context_t* ctx, tzd_env_t env, void* reserved) {\n"
           << "    (void)ctx;\n"
           << "    (void)env;\n"
           << "    (void)reserved;\n"
           << "    return 0; // return < 0 to abort loading\n"
           << "}\n\n"
           << "extern \"C\" __declspec(dllexport) double tzd_native_add(double a, double b) {\n"
           << "    return a + b;\n"
           << "}\n";
    }

    printBanner();
    std::cout << "  \033[92m✔\033[0m 已创建包脚手架: \033[96m" << root.string() << "\033[0m\n"
              << "    \033[90m清单:\033[0m tzdpkg.json\n"
              << "    \033[90m入口:\033[0m " << m.entry << "\n";
    if (withNative) {
        std::cout << "    \033[90m原生:\033[0m native/" << name << "_native.cpp (编译为 .dll 后可执行 tzdpkg pack)\n";
    }
    std::cout << "\n";
    return 0;
}

int cmdAddNative(const std::vector<std::string>& args) {
    std::string platform = "auto";
    std::vector<std::string> pos;
    for (size_t i = 0; i < args.size(); ++i) {
        if ((args[i] == "--platform" || args[i] == "-p") && i + 1 < args.size()) {
            platform = args[++i];
        } else if (!args[i].empty() && args[i][0] != '-') {
            pos.push_back(args[i]);
        }
    }
    if (pos.empty()) {
        std::cerr << "  \033[91m[ERR]\033[0m 用法: tzdpkg add-native [dir] <lib1> [lib2 ...]\n";
        return 1;
    }

    std::error_code ec;
    std::string dir = ".";
    size_t libStart = 0;
    if (fs::is_directory(pos[0], ec) || fs::exists(fs::path(pos[0]) / "tzdpkg.json", ec)) {
        dir = pos[0];
        libStart = 1;
    }
    if (libStart >= pos.size()) {
        std::cerr << "  \033[91m[ERR]\033[0m 请指定至少一个 .dll / .so / .dylib 文件\n";
        return 1;
    }

    fs::path manifestFile = fs::path(dir) / "tzdpkg.json";
    if (!fs::exists(manifestFile, ec)) {
        std::cerr << "  \033[91m[ERR]\033[0m 未找到 tzdpkg.json: " << manifestFile.string() << "\n";
        return 1;
    }
    std::ifstream mfs(manifestFile);
    std::stringstream ss;
    ss << mfs.rdbuf();
    tzdpkg::PackageManifest m;
    std::string err;
    if (!tzdpkg::parseManifestJson(ss.str(), m, err)) {
        std::cerr << "  \033[91m[ERR]\033[0m " << err << "\n";
        return 1;
    }

    auto appendUnique = [](std::vector<std::string>& vec, const std::string& val) {
        if (std::find(vec.begin(), vec.end(), val) == vec.end()) {
            vec.push_back(val);
        }
    };

    fs::path nativeDir = fs::path(dir) / "native";
    fs::create_directories(nativeDir, ec);

    printBanner();
    size_t added = 0;
    for (size_t i = libStart; i < pos.size(); ++i) {
        fs::path src(pos[i]);
        if (!fs::exists(src, ec) || !fs::is_regular_file(src, ec)) {
            std::cerr << "  \033[91m[ERR]\033[0m 找不到原生库文件: " << pos[i] << "\n";
            return 1;
        }
        fs::path dst = nativeDir / src.filename();
        if (fs::weakly_canonical(src, ec) != fs::weakly_canonical(dst, ec)) {
            fs::copy_file(src, dst, fs::copy_options::overwrite_existing, ec);
            if (ec) {
                std::cerr << "  \033[91m[ERR]\033[0m 复制失败: " << src.string() << " -> " << ec.message() << "\n";
                return 1;
            }
        }

        std::string relPath = "native/" + src.filename().string();
        std::string plat = platform;
        if (plat == "auto") {
            std::string ext = src.extension().string();
            std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            if (ext == ".so") plat = "linux";
            else if (ext == ".dylib") plat = "macos";
            else plat = "win";
        }
        if (plat == "win" || plat == "windows") {
            appendUnique(m.nativeWin, relPath);
            appendUnique(m.nativeDlls, relPath);
        } else if (plat == "linux") {
            appendUnique(m.nativeLinux, relPath);
        } else if (plat == "macos" || plat == "darwin") {
            appendUnique(m.nativeMacos, relPath);
        } else {
            appendUnique(m.nativeDlls, relPath);
        }
        std::cout << "  \033[92m✔\033[0m 已添加原生依赖 [\033[96m" << plat << "\033[0m]: " << relPath << "\n";
        ++added;
    }

    {
        std::ofstream outMf(manifestFile, std::ios::trunc);
        outMf << tzdpkg::serializeManifestJson(m);
    }
    std::cout << "  \033[90m已更新:\033[0m " << manifestFile.string() << " (共添加 " << added << " 个原生库)\n\n";
    return 0;
}

int cmdPack(const std::vector<std::string>& args) {
    std::string dir = ".";
    std::string outPath;
    for (size_t i = 0; i < args.size(); ++i) {
        if ((args[i] == "-o" || args[i] == "--output") && i + 1 < args.size()) {
            outPath = args[++i];
        } else if (args[i][0] != '-') {
            dir = args[i];
        }
    }

    std::error_code ec;
    fs::path manifestFile = fs::path(dir) / "tzdpkg.json";
    if (!fs::exists(manifestFile, ec)) {
        std::cerr << "  \033[91m[ERR]\033[0m 未找到 tzdpkg.json: " << manifestFile.string() << "\n";
        return 1;
    }
    std::ifstream mfs(manifestFile);
    std::stringstream ss;
    ss << mfs.rdbuf();
    tzdpkg::PackageManifest m;
    std::string err;
    if (!tzdpkg::parseManifestJson(ss.str(), m, err)) {
        std::cerr << "  \033[91m[ERR]\033[0m " << err << "\n";
        return 1;
    }
    if (outPath.empty()) {
        outPath = m.name + "-" + m.version + ".tzdpkg";
    }

    printBanner();
    std::cout << "  \033[96m打包:\033[0m " << m.name << " \033[90mv" << m.version << "\033[0m -> \033[97m" << outPath << "\033[0m\n\n";

    TzdProgressBar bar(1, "打包压缩", 28, "cyan");
    g_activeBar = &bar;
    tzdpkg::PackageArchive info;
    bool ok = tzdpkg::packDirectoryToArchive(dir, outPath, info, err, archiveProgressCb);
    g_activeBar = nullptr;

    if (!ok) {
        bar.fail(err);
        return 1;
    }

    size_t dllCount = 0;
    for (const auto& e : info.entries) {
        if (e.kind == tzdpkg::EntryKind::NativeDll) ++dllCount;
    }
    auto pkgBytes = fs::file_size(outPath, ec);
    bar.finish("已生成 " + outPath);
    std::cout << "  \033[90m文件:\033[0m " << info.entries.size() << " 个"
              << " · \033[90mNative DLL:\033[0m " << dllCount << " 个"
              << " · \033[90m体积:\033[0m " << pkgBytes << " bytes\n"
              << "  \033[90mSHA256:\033[0m " << info.sha256Hex << "\n\n";
    return 0;
}

int cmdInstall(const std::vector<std::string>& args) {
    std::string target;
    bool force = false;
    bool noCache = false;
    for (const auto& a : args) {
        if (a == "--force" || a == "-f") force = true;
        else if (a == "--no-cache") noCache = true;
        else if (target.empty() && a[0] != '-') target = a;
    }
    if (target.empty()) {
        std::cerr << "  \033[91m[ERR]\033[0m 请指定要安装的 .tzdpkg 文件或本地包目录\n";
        return 1;
    }

    std::error_code ec;
    fs::path pkgRoot = getPackagesRoot();
    fs::create_directories(pkgRoot, ec);

    printBanner();
    tzdpkg::PackageArchive archive;
    std::string err;
    fs::path installDir;

    if (fs::is_directory(target, ec)) {
        // Install directly from local directory
        fs::path mf = fs::path(target) / "tzdpkg.json";
        if (!fs::exists(mf, ec)) {
            std::cerr << "  \033[91m[ERR]\033[0m 目录中缺少 tzdpkg.json\n";
            return 1;
        }
        std::ifstream ifs(mf);
        std::stringstream ss;
        ss << ifs.rdbuf();
        archive.manifestJson = ss.str();
        if (!tzdpkg::parseManifestJson(archive.manifestJson, archive.manifest, err)) {
            std::cerr << "  \033[91m[ERR]\033[0m " << err << "\n";
            return 1;
        }
        installDir = pkgRoot / archive.manifest.name;
        if (fs::exists(installDir, ec)) {
            if (!force) {
                std::cout << "  \033[33m[WARN]\033[0m 包 '" << archive.manifest.name << "' 已存在，使用 --force 覆盖安装\n";
            }
            fs::remove_all(installDir, ec);
        }
        fs::copy(fs::path(target), installDir, fs::copy_options::recursive | fs::copy_options::overwrite_existing, ec);
        if (ec) {
            std::cerr << "  \033[91m[ERR]\033[0m 复制目录失败: " << ec.message() << "\n";
            return 1;
        }
        std::cout << "  \033[92m✔\033[0m 已从目录安装 \033[1;97m" << archive.manifest.name
                  << "\033[0m \033[90mv" << archive.manifest.version << "\033[0m -> " << installDir.string() << "\n";
    } else {
        std::cout << "  \033[96m安装:\033[0m " << target << "\n";
        if (!tzdpkg::readArchive(target, archive, err, true)) {
            std::cerr << "  \033[91m[ERR]\033[0m " << err << "\n";
            return 1;
        }
        installDir = pkgRoot / archive.manifest.name;
        if (fs::exists(installDir, ec)) {
            if (force) fs::remove_all(installDir, ec);
            else fs::remove_all(installDir, ec);
        }

        TzdProgressBar bar(archive.entries.size(), "解压安装", 28, "cyan");
        g_activeBar = &bar;
        bool ok = tzdpkg::extractArchiveToDir(archive, installDir.string(), err, archiveProgressCb);
        g_activeBar = nullptr;
        if (!ok) {
            bar.fail(err);
            return 1;
        }
        bar.finish(archive.manifest.name + " v" + archive.manifest.version + " 已安装");
    }

    // Ensure platform native libraries (.dll on Windows, .so on Linux, .dylib on macOS) are indexed in native/
#ifdef _WIN32
    const std::string targetExt = ".dll";
    const auto& platformLibs = archive.manifest.nativeWin;
#elif defined(__APPLE__)
    const std::string targetExt = ".dylib";
    const auto& platformLibs = archive.manifest.nativeMacos;
#else
    const std::string targetExt = ".so";
    const auto& platformLibs = archive.manifest.nativeLinux;
#endif
    std::vector<std::string> stagedLibs = platformLibs;
#ifdef _WIN32
    for (const auto& d : archive.manifest.nativeDlls) {
        if (std::find(stagedLibs.begin(), stagedLibs.end(), d) == stagedLibs.end()) {
            stagedLibs.push_back(d);
        }
    }
#endif
    for (const auto& libRel : stagedLibs) {
        fs::path src = installDir / fs::path(libRel);
        if (fs::exists(src, ec)) {
            fs::path nativeDir = installDir / "native";
            fs::create_directories(nativeDir, ec);
            fs::path dst = nativeDir / src.filename();
            if (fs::weakly_canonical(src, ec) != fs::weakly_canonical(dst, ec)) {
                fs::copy_file(src, dst, fs::copy_options::overwrite_existing, ec);
            }
        }
    }
    for (auto it = fs::recursive_directory_iterator(installDir, ec);
         !ec && it != fs::recursive_directory_iterator(); ++it) {
        if (it->is_regular_file(ec)) {
            std::string ext = it->path().extension().string();
            std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            if (ext == targetExt) {
                fs::path nativeDir = installDir / "native";
                fs::create_directories(nativeDir, ec);
                fs::path dst = nativeDir / it->path().filename();
                if (fs::weakly_canonical(it->path(), ec) != fs::weakly_canonical(dst, ec)) {
                    fs::copy_file(it->path(), dst, fs::copy_options::overwrite_existing, ec);
                }
            }
        }
    }
    size_t dllCount = 0;
    fs::path nativeDirCheck = installDir / "native";
    if (fs::exists(nativeDirCheck, ec)) {
        for (const auto& ne : fs::directory_iterator(nativeDirCheck, ec)) {
            if (ne.is_regular_file(ec)) {
                std::string ext = ne.path().extension().string();
                std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
                if (ext == targetExt) ++dllCount;
            }
        }
    }
    if (dllCount > 0) {
        std::cout << "  \033[96m[Native]\033[0m 已关联 " << dllCount << " 个原生 DLL 模块 (自动支持 native fun 加载)\n";
    }

    if (!noCache) {
        size_t cached = 0, failed = 0;
        warmupPackageJitCache(installDir, archive.manifest, cached, failed);
    }

    std::cout << "  \033[90m导入方式:\033[0m import \"" << archive.manifest.name << "\";\n\n";
    return 0;
}

int cmdUninstall(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cerr << "  \033[91m[ERR]\033[0m 请指定要卸载的包名\n";
        return 1;
    }
    std::string name = args[0];
    fs::path pkgDir = getPackagesRoot() / name;
    std::error_code ec;
    printBanner();
    if (!fs::exists(pkgDir, ec)) {
        std::cerr << "  \033[91m[ERR]\033[0m 未找到已安装的包: " << name << "\n";
        return 1;
    }
    fs::remove_all(pkgDir, ec);
    if (ec) {
        std::cerr << "  \033[91m[ERR]\033[0m 卸载失败: " << ec.message() << "\n";
        return 1;
    }
    std::cout << "  \033[92m✔\033[0m 已卸载包: \033[1;97m" << name << "\033[0m\n\n";
    return 0;
}

int cmdList() {
    printBanner();
    fs::path pkgRoot = getPackagesRoot();
    std::error_code ec;
    std::cout << "  \033[90m包目录:\033[0m " << pkgRoot.string() << "\n\n";
    if (!fs::exists(pkgRoot, ec) || !fs::is_directory(pkgRoot, ec)) {
        std::cout << "  \033[90m(暂无已安装的包)\033[0m\n\n";
        return 0;
    }

    size_t count = 0;
    std::cout << "  \033[1;97m" << std::left << std::setw(20) << "包名"
              << std::setw(12) << "版本"
              << std::setw(12) << "Native DLL"
              << "入口\033[0m\n"
              << "  \033[90m──────────────────────────────────────────────────────────\033[0m\n";
    for (const auto& entry : fs::directory_iterator(pkgRoot, ec)) {
        if (!entry.is_directory(ec)) continue;
        fs::path mf = entry.path() / "tzdpkg.json";
        if (!fs::exists(mf, ec)) continue;
        std::ifstream ifs(mf);
        std::stringstream ss;
        ss << ifs.rdbuf();
        tzdpkg::PackageManifest m;
        std::string err;
        if (!tzdpkg::parseManifestJson(ss.str(), m, err)) continue;

        size_t dlls = 0;
        if (fs::exists(entry.path() / "native", ec)) {
            for (const auto& f : fs::directory_iterator(entry.path() / "native", ec)) {
                if (f.path().extension() == ".dll") ++dlls;
            }
        }
        std::cout << "  \033[96m" << std::left << std::setw(20) << m.name << "\033[0m"
                  << std::setw(12) << m.version
                  << std::setw(12) << (dlls > 0 ? (std::to_string(dlls) + " 个") : "-")
                  << "\033[90m" << m.entry << "\033[0m\n";
        ++count;
    }
    if (count == 0) std::cout << "  \033[90m(暂无已安装的包)\033[0m\n";
    std::cout << "\n";
    return 0;
}

int cmdInfo(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cerr << "  \033[91m[ERR]\033[0m 请指定 .tzdpkg 文件或已安装包名\n";
        return 1;
    }
    std::error_code ec;
    printBanner();
    std::string target = args[0];
    if (fs::exists(target, ec) && !fs::is_directory(target, ec)) {
        tzdpkg::PackageArchive ar;
        std::string err;
        if (!tzdpkg::readArchive(target, ar, err, false)) {
            std::cerr << "  \033[91m[ERR]\033[0m " << err << "\n";
            return 1;
        }
        std::cout << "  \033[96m名称:\033[0m " << ar.manifest.name << " \033[90mv" << ar.manifest.version << "\033[0m\n"
                  << "  \033[96m作者:\033[0m " << ar.manifest.author << "\n"
                  << "  \033[96m描述:\033[0m " << ar.manifest.description << "\n"
                  << "  \033[96m入口:\033[0m " << ar.manifest.entry << "\n"
                  << "  \033[96mSHA256:\033[0m " << ar.sha256Hex << "\n"
                  << "  \033[96m条目 (" << ar.entries.size() << "):\033[0m\n";
        for (const auto& e : ar.entries) {
            const char* tag = (e.kind == tzdpkg::EntryKind::NativeDll) ? "\033[33m[DLL]\033[0m"
                            : (e.kind == tzdpkg::EntryKind::TzdScript) ? "\033[96m[TZD]\033[0m"
                                                                       : "\033[90m[RES]\033[0m";
            std::cout << "    " << tag << " " << e.relativePath << " (" << e.rawSize << " B)\n";
        }
        std::cout << "\n";
        return 0;
    }

    fs::path pkgDir = getPackagesRoot() / target;
    fs::path mf = pkgDir / "tzdpkg.json";
    if (!fs::exists(mf, ec)) {
        std::cerr << "  \033[91m[ERR]\033[0m 未找到包: " << target << "\n";
        return 1;
    }
    std::ifstream ifs(mf);
    std::stringstream ss;
    ss << ifs.rdbuf();
    tzdpkg::PackageManifest m;
    std::string err;
    if (!tzdpkg::parseManifestJson(ss.str(), m, err)) {
        std::cerr << "  \033[91m[ERR]\033[0m " << err << "\n";
        return 1;
    }
    std::cout << "  \033[96m名称:\033[0m " << m.name << " \033[90mv" << m.version << "\033[0m\n"
              << "  \033[96m路径:\033[0m " << pkgDir.string() << "\n"
              << "  \033[96m入口:\033[0m " << m.entry << "\n"
              << "  \033[96m描述:\033[0m " << m.description << "\n\n";
    return 0;
}

int cmdCache(const std::vector<std::string>& args) {
    printBanner();
    fs::path pkgRoot = getPackagesRoot();
    std::error_code ec;
    if (!fs::exists(pkgRoot, ec)) {
        std::cout << "  \033[90m(暂无已安装的包)\033[0m\n\n";
        return 0;
    }

    std::vector<fs::path> dirs;
    if (!args.empty()) {
        fs::path d = pkgRoot / args[0];
        if (!fs::exists(d, ec)) {
            std::cerr << "  \033[91m[ERR]\033[0m 未找到包: " << args[0] << "\n";
            return 1;
        }
        dirs.push_back(d);
    } else {
        for (const auto& e : fs::directory_iterator(pkgRoot, ec)) {
            if (e.is_directory(ec) && fs::exists(e.path() / "tzdpkg.json", ec)) {
                dirs.push_back(e.path());
            }
        }
    }

    for (const auto& d : dirs) {
        std::ifstream ifs(d / "tzdpkg.json");
        std::stringstream ss;
        ss << ifs.rdbuf();
        tzdpkg::PackageManifest m;
        std::string err;
        if (!tzdpkg::parseManifestJson(ss.str(), m, err)) continue;
        std::cout << "  \033[96m预热包:\033[0m " << m.name << "\n";
        size_t c = 0, f = 0;
        warmupPackageJitCache(d, m, c, f);
    }
    std::cout << "\n";
    return 0;
}

} // namespace

int main(int argc, char* argv[]) {
    enableVtConsole();
    if (argc < 2) {
        printHelp();
        return 0;
    }

    std::string cmd = argv[1];
    std::vector<std::string> args;
    for (int i = 2; i < argc; ++i) args.emplace_back(argv[i]);

    if (cmd == "--help" || cmd == "-h" || cmd == "help") {
        printHelp();
        return 0;
    }
    if (cmd == "init") return cmdInit(args);
    if (cmd == "add-native" || cmd == "add-dll") return cmdAddNative(args);
    if (cmd == "pack") return cmdPack(args);
    if (cmd == "install") return cmdInstall(args);
    if (cmd == "uninstall" || cmd == "remove") return cmdUninstall(args);
    if (cmd == "list" || cmd == "ls") return cmdList();
    if (cmd == "info" || cmd == "show") return cmdInfo(args);
    if (cmd == "cache" || cmd == "warmup") return cmdCache(args);

    std::cerr << "  \033[91m[ERR]\033[0m 未知命令: " << cmd << " (使用 tzdpkg --help 查看帮助)\n";
    return 1;
}
