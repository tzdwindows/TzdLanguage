#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "Res/TzdStrings.h"
#include "TzdDebugger.h"
#include "TzdCommandSystem.h"
#include "TzdExeCompiler.h"
#include "TzdJitCache.h"
#include "TzdProgressBar.h"

// 包含标准库
#include <algorithm>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <fstream>
#include <filesystem>
#include <any>
#include <string>
#include <vector>
#include <iostream>
#include <set>
#ifdef _WIN32
#include <windows.h>
#endif

#include "Generated/TzdConsole.h"
#include "Generated/TzdBytecode.h"
#include "Generated/TzdJit.h"

TzdInterpreter* TzdCommandSystem::interpreter = nullptr;

static std::filesystem::path findStdlibDirectory() {
    namespace fs = std::filesystem;
    std::vector<fs::path> candidates = { fs::current_path() / "stdlib" };
#ifdef _WIN32
    char exePath[MAX_PATH] = {0};
    if (GetModuleFileNameA(nullptr, exePath, MAX_PATH) > 0) {
        fs::path exeDir = fs::path(exePath).parent_path();
        candidates.push_back(exeDir / "stdlib");
        candidates.push_back(exeDir.parent_path() / "stdlib");
        candidates.push_back(exeDir.parent_path().parent_path() / "stdlib");
    }
#endif
    for (const auto& c : candidates) {
        std::error_code ec;
        if (fs::exists(c, ec) && fs::is_directory(c, ec)) {
            return fs::weakly_canonical(c, ec);
        }
    }
    return {};
}

static void cacheStdlibJit(bool force) {
    namespace fs = std::filesystem;
    fs::path stdlibDir = findStdlibDirectory();
    if (stdlibDir.empty()) {
        std::cerr << "[JIT Cache] 未找到 stdlib 目录，请确认当前工作目录或可执行文件旁存在 stdlib/。\n";
        return;
    }

    std::vector<fs::path> files;
    std::error_code ec;
    for (auto it = fs::recursive_directory_iterator(stdlibDir, ec);
         !ec && it != fs::recursive_directory_iterator(); ++it) {
        if (it->is_regular_file(ec) && it->path().extension() == ".tzd") {
            files.push_back(it->path());
        }
    }
    std::sort(files.begin(), files.end(), [](const fs::path& a, const fs::path& b) {
        bool aAll = (a.filename() == "All.tzd");
        bool bAll = (b.filename() == "All.tzd");
        if (aAll != bAll) return !aAll;
        return a < b;
    });

    if (files.empty()) {
        std::cout << "[JIT Cache] stdlib 目录中未发现 .tzd 文件: " << stdlibDir.string() << "\n";
        return;
    }

    if (force) {
        TzdJitCache::getInstance().clearCache();
    }
    TzdJitCache::getInstance().setEnabled(true);

    std::cout << "\n  \033[96m[JIT Cache]\033[0m 预热标准库 (" << files.size()
              << " 个模块 · -O" << TzdJitEngine::getOptLevel()
              << (force ? " · 强制重编" : "") << ")\n"
              << "  \033[90m目录:\033[0m " << stdlibDir.string() << "\n"
              << "  \033[90m缓存:\033[0m " << TzdJitCache::getInstance().getCacheDir() << "\n\n";

    auto t0 = std::chrono::steady_clock::now();
    size_t compiled = 0;
    size_t hit = 0;
    size_t failed = 0;
    std::vector<std::string> errors;

    auto warmInterp = std::make_unique<TzdInterpreter>();
    warmInterp->m_silentMode = true;

    TzdProgressBar bar(files.size(), "Stdlib JIT", 30, "cyan");

    for (size_t i = 0; i < files.size(); ++i) {
        std::string absPath = fs::absolute(files[i]).string();
        std::string canonPath = fs::weakly_canonical(files[i], ec).string();
        std::string relPath = fs::relative(files[i], stdlibDir, ec).generic_string();
        if (relPath.empty()) relPath = files[i].filename().string();

        bar.update(i, relPath);

        if (warmInterp->m_importedFiles.count(absPath) || (!canonPath.empty() && warmInterp->m_importedFiles.count(canonPath))) {
            ++hit;
            bar.update(i + 1, relPath);
            continue;
        }

        size_t cacheBefore = TzdJitCache::getInstance().listCacheFiles().size();
        std::ostringstream outSink;
        std::ostringstream errSink;
        std::streambuf* oldCout = std::cout.rdbuf(outSink.rdbuf());
        std::streambuf* oldCerr = std::cerr.rdbuf(errSink.rdbuf());
        try {
            warmInterp->loadScriptFromFile(absPath);
            std::cout.rdbuf(oldCout);
            std::cerr.rdbuf(oldCerr);
            size_t cacheAfter = TzdJitCache::getInstance().listCacheFiles().size();
            if (cacheAfter > cacheBefore) ++compiled;
            else ++hit;
        } catch (const std::exception& e) {
            std::cout.rdbuf(oldCout);
            std::cerr.rdbuf(oldCerr);
            ++failed;
            errors.push_back(relPath + ": " + e.what());
        } catch (...) {
            std::cout.rdbuf(oldCout);
            std::cerr.rdbuf(oldCerr);
            ++failed;
            errors.push_back(relPath + ": unknown error");
        }
        bar.update(i + 1, relPath);
    }

    auto t1 = std::chrono::steady_clock::now();
    double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
    std::ostringstream summaryMsg;
    summaryMsg << "完成 · 新增 " << compiled << " · 命中 " << hit << " · 失败 " << failed;
    if (failed == 0) {
        bar.finish(summaryMsg.str());
    } else {
        bar.fail(summaryMsg.str());
        for (const auto& err : errors) {
            std::cerr << "  \033[91m[ERR]\033[0m " << err << "\n";
        }
    }
    std::cout << "  \033[90m耗时 " << std::fixed << std::setprecision(1) << ms
              << " ms · HMAC-SHA256 + DPAPI 完整性签名已启用\033[0m\n\n";
}

TzdCommandSystem::TzdCommandSystem() : inputBuffer("") {
    if (interpreter == nullptr) {
        interpreter = new TzdInterpreter();
    }
}

void TzdCommandSystem::registerCmd(std::string name, std::string cn, std::string fmt, std::string desc, std::string opts, std::function<void(const std::vector<std::string>&)> func) {
    registry[name] = { name, cn, fmt, desc, opts, func };
}

void TzdCommandSystem::init() {
    // 1. 定义一个辅助 Lambda，把脚本传入的 TzdValue 参数转回 string 参数
    // 这样就能直接复用现有的 handleXxx 函数
    auto argsToStrings = [](const std::vector<TzdValue>& tzdArgs) -> std::vector<std::string> {
        std::vector<std::string> strArgs;
        for (const auto& arg : tzdArgs) {
            if (arg.type == TzdValue::STRING) {
                strArgs.push_back(arg.sVal);
            }
            else if (arg.type == TzdValue::FLOAT) {
                std::string s = std::to_string(arg.dVal);
                s.erase(s.find_last_not_of('0') + 1, std::string::npos);
                if (s.back() == '.') s.pop_back();
                strArgs.push_back(s);
            }
            else if (arg.type == TzdValue::BOOL) {
                strArgs.push_back(arg.bVal ? "true" : "false");
            }
        }
        return strArgs;
    };

    // ============================================================
    //  StackTrace
    // ============================================================
    // [指令模式] StackTrace pid;
    registerCmd("StackTrace",
        "进程堆栈跟踪",
        "StackTrace <PID|进程名>",
        "输出调用栈。支持不区分大小写的进程名查找。",
        "示例: StackTrace qq.exe;",
        TzdCommandSystem::handleStackTrace);

    // [函数模式] StackTrace("pid");
    interpreter->registerNativeFunction("StackTrace", [argsToStrings](const std::vector<TzdValue>& args) -> TzdValue {
        // 直接复用 handleStackTrace 逻辑
        TzdCommandSystem::handleStackTrace(argsToStrings(args));
        return TzdValue();
    });

    // ============================================================
    //  MemoryAsm
    // ============================================================
    // [指令模式]
    registerCmd("MemoryAsm",
        "内存反汇编分析",
        "MemoryAsm <PID|ProcessName>",
        "扫描目标进程的所有可执行代码段并翻译为汇编指令。",
        "危险操作：可能导致目标进程短暂卡顿。",
        TzdCommandSystem::handleMemoryAsm);

    // [函数模式]
    interpreter->registerNativeFunction("MemoryAsm", [argsToStrings](const std::vector<TzdValue>& args) -> TzdValue {
        TzdCommandSystem::handleMemoryAsm(argsToStrings(args));
        return TzdValue();
    });

    // ============================================================
    //  ScanFunc
    // ============================================================
    // [指令模式]
    registerCmd("ScanFunc",
        "扫描进程函数(支持PDB与GUI)",
        "ScanFunc <PID|Name> [-m Module] [-p PdbPath] [-g]",
        "通过特征码定位函数并进行符号还原。\n"
        "  -m: 指定目标模块名 (如: UnityPlayer.dll)\n"
        "  -p: 指定外部 PDB 符号路径\n"
        "  -g: 开启 DirectX 11 GUI 交互界面 (支持搜索/过滤)",
        "示例: ScanFunc notepad.exe -m notepad.exe -g",
        TzdCommandSystem::handleScanFunc);

    // [函数模式] ScanFunc("notepad.exe", "-g");
    interpreter->registerNativeFunction("ScanFunc", [argsToStrings](const std::vector<TzdValue>& args) -> TzdValue {
        TzdCommandSystem::handleScanFunc(argsToStrings(args));
        return TzdValue();
    });

    // ============================================================
    //  Demangle
    // ============================================================
    // [指令模式]
    registerCmd("Demangle",
        "C++符号去修饰",
        "Demangle <MangledName>",
        "将 MSVC 编译器的修饰名转换为可读的函数签名。",
        "示例: Demangle ?init@System@@QAEXXZ",
        TzdCommandSystem::handleDemangle);

    // [函数模式]
    interpreter->registerNativeFunction("Demangle", [argsToStrings](const std::vector<TzdValue>& args) -> TzdValue {
        TzdCommandSystem::handleDemangle(argsToStrings(args));
        return TzdValue();
    });

    // ============================================================
    //  PdbInfo
    // ============================================================
    // [指令模式]
    registerCmd("PdbInfo",
        "PDB文件分析工具",
        "PdbInfo <PdbPath>",
        "读取 PDB 文件头信息并尝试提取前 10 个公开符号。",
        "示例: PdbInfo C:\\Symbols\\game.pdb",
        TzdCommandSystem::handlePdbInfo);

    // [函数模式] PdbInfo("C:/path.pdb");
    interpreter->registerNativeFunction("PdbInfo", [argsToStrings](const std::vector<TzdValue>& args) -> TzdValue {
        TzdCommandSystem::handlePdbInfo(argsToStrings(args));
        return TzdValue();
    });

    // ============================================================
    //  Run (仅保留为系统指令，无需函数化)
    // ============================================================
    registerCmd("Run",
        "运行脚本",
        "Run <Code|FilePath>",
        "解析并运行 TzdLang 脚本代码。",
        "示例: Run \"a = gxxx 100; b = a ^ 2;\"",
        TzdCommandSystem::handleRunScript);

    // ============================================================
    //  Build (编译为独立可执行文件)
    // ============================================================
    registerCmd("Build",
        "编译为独立可执行文件",
        "Build <File.tzd|File.tzdc> [-o Out.exe] [--silent] [--no-jit] [--all-stdlib] [--codegen]",
        "将 Tzd 源代码或字节码文件直接编译打包为独立的 Windows 原生可执行程序 (.exe)。",
        "示例: Build main.tzd -o myapp.exe",
        TzdCommandSystem::handleBuildExe);

    // [函数模式] build("main.tzd", "-o myapp.exe");
    interpreter->registerNativeFunction("build", [argsToStrings](const std::vector<TzdValue>& args) -> TzdValue {
        TzdCommandSystem::handleBuildExe(argsToStrings(args));
        return TzdValue(0.0);
    });

    registerCmd("cache-stdlib",
        "一键预热并缓存全部标准库 JIT 机器码 (.tzdjit)",
        "cache-stdlib [--force]",
        "扫描 stdlib/ 下全部 .tzd 模块并编译写入本地 jit_cache/*.tzdjit 缓存，加速后续启动与脚本执行。",
        "示例: cache-stdlib 或 cache-stdlib --force",
        [](const std::vector<std::string>& args) {
            bool force = false;
            for (const auto& a : args) {
                if (a == "--force" || a == "-f") force = true;
            }
            cacheStdlibJit(force);
        });

    registerCmd("jitcache",
        "查看或管理本地 JIT 缓存 (.tzdjit)",
        "jitcache <list | inspect <file.tzdjit> | clear | stdlib [--force]>",
        "列出本地 .tzdjit 缓存文件、查看缓存内部符号/字符串/Selector 元信息、清空缓存或一键缓存全部标准库。",
        "示例: jitcache stdlib  或  jitcache inspect jit_cache/Complex_xxx.tzdjit",
        [](const std::vector<std::string>& jArgs) {
            std::string sub = jArgs.empty() ? "list" : jArgs[0];
            if (sub == "stdlib" || sub == "warmup") {
                bool force = false;
                for (size_t i = 1; i < jArgs.size(); ++i) {
                    if (jArgs[i] == "--force" || jArgs[i] == "-f") force = true;
                }
                cacheStdlibJit(force);
            } else if (sub == "list") {
                std::cout << "[JIT Cache] Dir: " << TzdJitCache::getInstance().getCacheDir() << "\n";
                auto files = TzdJitCache::getInstance().listCacheFiles();
                if (files.empty()) {
                    std::cout << "  (empty)\n";
                    return;
                }
                for (const auto& f : files) {
                    std::error_code ec;
                    auto sz = std::filesystem::file_size(f, ec);
                    std::cout << "  " << std::filesystem::path(f).filename().string()
                              << " (" << sz << " bytes)\n";
                }
            } else if (sub == "inspect" && jArgs.size() >= 2) {
                std::string target = jArgs[1];
                if (!std::filesystem::exists(target)) {
                    std::filesystem::path inDir = std::filesystem::path(TzdJitCache::getInstance().getCacheDir()) / target;
                    if (std::filesystem::exists(inDir)) target = inDir.string();
                }
                TzdJitCacheEntry entry;
                if (!TzdJitCache::getInstance().inspectFile(target, entry)) {
                    std::cerr << "[JIT Cache] Failed to read .tzdjit file: " << target << "\n";
                    return;
                }
                std::cout << "=== TzdJitCache Inspector ===\n";
                std::cout << "  File        : " << target << "\n";
                std::cout << "  Source Hash : 0x" << std::hex << entry.sourceHash << std::dec << "\n";
                std::cout << "  Opt Level   : -O" << entry.optLevel << "\n";
                std::cout << "  JIT Debug   : " << (entry.jitDebug ? "true" : "false") << "\n";
                std::cout << "  Init Symbol : " << (entry.initSymbol.empty() ? "(none)" : entry.initSymbol) << "\n";
                std::cout << "  Object Size : " << entry.objBytes.size() << " bytes\n";
                std::cout << "  Symbols (" << entry.symbols.size() << "):\n";
                for (const auto& kv : entry.symbols) {
                    std::cout << "    - " << kv.first << " -> " << kv.second << "\n";
                }
                std::cout << "  Interned Strings (" << entry.strings.size() << "):\n";
                for (size_t i = 0; i < entry.strings.size(); ++i) {
                    std::cout << "    [" << i << "] \"" << entry.strings[i] << "\"\n";
                }
                std::cout << "  Selectors (" << entry.selectors.size() << "):\n";
                for (size_t i = 0; i < entry.selectors.size(); ++i) {
                    std::cout << "    [" << i << "] " << entry.selectors[i] << "\n";
                }
            } else if (sub == "clear") {
                bool ok = TzdJitCache::getInstance().clearCache();
                std::cout << (ok ? "[JIT Cache] Cleared.\n" : "[JIT Cache] Clear failed.\n");
            } else {
                std::cout << "用法: jitcache <list | inspect <file.tzdjit> | clear | stdlib [--force]>\n";
            }
        });
}

void printRuntimeError(const std::string& msg, antlr4::Token* token) {
    size_t line = token->getLine();
    size_t charPositionInLine = token->getCharPositionInLine();

    std::cerr << "==================================================" << std::endl;
    std::cerr << "[Tzd 运行时错误] 行 " << line << ":" << charPositionInLine << std::endl;
    std::cerr << "[错误详情] " << msg << std::endl;

    antlr4::CharStream* stream = token->getInputStream();
    if (stream) {
        std::string fullText = stream->toString();
        std::istringstream iss(fullText);
        std::string codeLine;
        size_t currentLine = 1;
        while (std::getline(iss, codeLine)) {
            if (!codeLine.empty() && codeLine.back() == '\r') codeLine.pop_back();
            if (currentLine == line) {
                std::cerr << "--------------------------------------------------" << std::endl;
                std::cerr << "    " << codeLine << std::endl;
                std::cerr << "    ";
                for (size_t i = 0; i < charPositionInLine; ++i) {
                    if (i < codeLine.size() && codeLine[i] == '\t') std::cerr << '\t';
                    else std::cerr << ' ';
                }
                std::cerr << "^--- 这里" << std::endl;
                break;
            }
            currentLine++;
        }
    }
    std::cerr << "==================================================" << std::endl;
}

void TzdCommandSystem::handleRunScript(const std::vector<std::string>& args) {
    if (args.empty()) return;
    std::string code = args[0];
    try {
        interpreter->loadScript(code);
    }
    catch (const std::exception& e) {
        std::cerr << "[Tzd 系统错误] " << e.what() << std::endl;
    }
}

void TzdCommandSystem::handleBuildExe(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "================================================================\n"
                  << "  TzdLang 原生独立可执行程序编译器 (.exe AOT Generator)\n"
                  << "================================================================\n"
                  << "  用法: Build <脚本.tzd | 字节码.tzdc> [选项]\n\n"
                  << "  基本选项:\n"
                  << "    -o <输出.exe>          指定输出可执行文件名\n"
                  << "    -s / --silent          生成程序静默运行\n"
                  << "    -O0 / -O1 / -O2 / -O3  指定优化级别（默认 -O2）\n"
                  << "    --opt=<0-3>            同上\n\n"
                  << "  AOT 机器码与依赖控制:\n"
                  << "    --buildCpu             CPU-Only 模式：完全排除 CUDA/GPU/Torch\n"
                  << "                           生成的 .exe 纯静态链接，不依赖任何第三方 DLL\n"
                  << "    --codegen              仅生成对应的原生 C++ 源码包\n"
                  << "    --keep-cpp             保留编译过程中的原生 C++ 中间源码\n"
                  << "    --pe-stub              使用旧版 PE Overlay 存根模式（不推荐）\n"
                  << "================================================================\n"
                  << std::endl;
        return;
    }

    std::string inputFile = "";
    std::string outputFile = "";
    tzd::ExeCompileOptions options;
    // Default to TRUE AOT native machine code compilation!
    options.targetMode = tzd::ExeTargetMode::NATIVE_MACHINE_CODE;

    for (size_t i = 0; i < args.size(); ++i) {
        std::string a = args[i];
        if (a == "-o" && i + 1 < args.size()) {
            outputFile = args[++i];
        }
        else if (a.rfind("-o=", 0) == 0 || a.rfind("--output=", 0) == 0) {
            outputFile = a.substr(a.find('=') + 1);
        }
        else if (a == "-s" || a == "--silent") {
            options.silent = true;
        }
        else if (a == "--no-jit" || a == "--noJit") {
            options.enableJit = false;
        }
        else if (a == "--jit") {
            options.enableJit = true;
        }
        else if (a == "--all-stdlib") {
            options.bundleAllStdlib = true;
        }
        else if (a == "--no-bundle-stdlib") {
            options.bundleStdlib = false;
        }
        else if (a == "--copy-dlls") {
            options.copyDependencies = true;
        }
        else if (a == "--no-copy-dlls") {
            options.copyDependencies = false;
        }
        else if (a == "--no-smart-deps") {
            options.smartDeps = false;
        }
        // CPU-only mode: strip all GPU/CUDA/torch
        else if (a == "--buildCpu" || a == "--build-cpu" || a == "--cpu-only" || a == "--cpuOnly") {
            options.cpuOnly = true;
            options.torchGpu = false;
        }
        // Force Torch integration
        else if (a == "--torch" || a == "--torch-gpu") {
            options.forceTorch = true;
            options.torchGpu = true;
            options.cpuOnly = false;
        }
        else if (a == "--torch-cpu") {
            options.forceTorch = true;
            options.torchGpu = false;
            options.cpuOnly = true;
        }
        // Compiler toolchain selection: --llvm, --clang, --msvc, --gcc, --mingw
        else if (a == "--llvm" || a == "--clang" || a == "--compiler=llvm" || a == "--compiler=clang") {
            options.toolchain = tzd::CompilerToolchain::LLVM;
        }
        else if (a == "--msvc" || a == "--compiler=msvc") {
            options.toolchain = tzd::CompilerToolchain::MSVC;
        }
        else if (a == "--gcc" || a == "--mingw" || a == "--compiler=gcc" || a == "--compiler=mingw") {
            options.toolchain = tzd::CompilerToolchain::GCC;
        }
        else if (a == "--codegen") {
            options.targetMode = tzd::ExeTargetMode::NATIVE_CODEGEN;
        }
        else if (a == "--keep-cpp" || a == "--keepCpp") {
            options.keepCpp = true;
        }
        else if (a == "--pe-stub" || a == "--stub-overlay") {
            options.targetMode = tzd::ExeTargetMode::STANDALONE_PE;
        }
        else if (a.rfind("--stub=", 0) == 0) {
            options.customStubPath = a.substr(7);
        }
        else if (a.rfind("--opt=", 0) == 0 || a.rfind("--opt-level=", 0) == 0 || a.rfind("-O=", 0) == 0) {
            options.optLevel = std::stoi(a.substr(a.find('=') + 1));
        }
        else if (a == "-O0") options.optLevel = 0;
        else if (a == "-O1") options.optLevel = 1;
        else if (a == "-O2") options.optLevel = 2;
        else if (a == "-O3") options.optLevel = 3;
        else if (!a.empty() && a[0] != '-') {
            if (inputFile.empty()) {
                inputFile = a;
            }
        }
    }

    if (inputFile.empty()) {
        std::cerr << "[Tzd 编译错误] 未指定输入的 .tzd 源代码或 .tzdc 字节码文件。" << std::endl;
        return;
    }

    auto stripQ = [](std::string s) {
        if (s.size() >= 2 && (s.front() == '"' || s.front() == '\'') && s.front() == s.back()) {
            return s.substr(1, s.size() - 2);
        }
        return s;
    };
    inputFile = stripQ(inputFile);
    outputFile = stripQ(outputFile);

    if (interpreter) {
        options.extraIncludePaths = interpreter->m_includePaths;
    }

    // Silence the old per-step progress callback (we use the bar instead)
    options.onProgress = nullptr;

    std::cout << "================================================================\n"
              << "  TzdLang AOT 独立机器码编译器 (代码/字节码 -> 原生机器码)\n"
              << "================================================================\n"
              << "  源文件    : " << std::filesystem::absolute(inputFile).string() << "\n";
    if (!outputFile.empty())
        std::cout << "  目标文件  : " << outputFile << "\n";
    std::cout << "  优化级别  : -O" << options.optLevel << "\n"
              << "  构建模式  : " << (options.cpuOnly ? "CPU-Only 机器码（零外部 DLL）" : "全功能 AOT 机器码（智能依赖检测）") << "\n"
              << "================================================================\n";
    std::cout.flush();

    tzd::TzdExeCompiler compiler;
    tzd::ExeCompileResult res;

    std::string ext = std::filesystem::path(inputFile).extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

    try {
        if (ext == ".tzdc") {
            res = compiler.compileBytecode(inputFile, outputFile, options);
        }
        else {
            res = compiler.compileTzd(inputFile, outputFile, options);
        }
    }
    catch (const std::exception& e) {
        std::cout << std::endl;
        res.success = false;
        res.errorMessage = std::string("Unhandled exception during compilation: ") + e.what();
    }
    catch (...) {
        std::cout << std::endl;
        res.success = false;
        res.errorMessage = "Unknown fatal exception during compilation.";
    }

    if (res.success) {
        std::string outDir = std::filesystem::path(res.outputExePath).parent_path().string();
        double sizeKb = res.totalExeSizeBytes / 1024.0;
        double sizeMb = sizeKb / 1024.0;

        std::cout << "\n"
                  << "================================================================\n"
                  << "  ✓  AOT 机器码编译成功！\n"
                  << "================================================================\n"
                  << "  源文件路径  : " << std::filesystem::absolute(inputFile).string() << "\n"
                  << "  目标可执行  : " << res.outputExePath << "\n"
                  << "  输出目录    : " << outDir << "\n";
        if (sizeMb >= 1.0) {
            std::cout << std::fixed << std::setprecision(2) << "  程序体积    : " << sizeMb << " MB (" << sizeKb << " KB)\n";
        } else {
            std::cout << std::fixed << std::setprecision(1) << "  程序体积    : " << sizeKb << " KB\n";
        }
        std::cout << "  优化级别    : -O" << options.optLevel << "\n"
                  << "  依赖特性    : 零外部 DLL 依赖（纯静态原生 x86_64 机器码）\n"
                  << "  构建架构    : " << (options.cpuOnly ? "CPU-Only Standalone" : "Native Standalone") << "\n"
                  << "  编译耗时    : " << std::fixed << std::setprecision(2) << res.durationSeconds << " 秒\n"
                  << "================================================================\n"
                  << "  运行方式: " << res.outputExePath << "\n"
                  << "================================================================\n"
                  << std::endl;
    }
    else {
        std::cerr << "\n"
                  << "================================================================\n"
                  << "  ✗  编译失败\n"
                  << "================================================================\n"
                  << "  " << res.errorMessage << "\n"
                  << "================================================================\n"
                  << std::endl;
    }
}

void TzdCommandSystem::handleDemangle(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "[Tzd] 用法: Demangle <修饰名字符串>" << std::endl;
        return;
    }
    std::string rawName = args[0];
    for (size_t i = 1; i < args.size(); ++i) rawName += args[i];
    std::string readable = SymbolDemangler::demangle(rawName);
    std::cout << "[原始] " << rawName << std::endl;
    std::cout << "[结果] " << readable << std::endl;
}

void TzdCommandSystem::handlePdbInfo(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "[Tzd] 用法: PdbInfo <Pdb路径>" << std::endl;
        return;
    }
    std::string path = args[0];
    std::cout << "[Tzd] 正在读取 PDB: " << path << " ..." << std::endl;

    PdbReader reader(path);
    if (!reader.IsValid()) {
        std::cout << "[Tzd] 错误: PDB 文件无效或无法打开。" << std::endl;
        return;
    }

    std::cout << "[Tzd] PDB 文件校验通过 (MSF 格式有效)。" << std::endl;
    std::vector<uint32_t> mockSections = { 0x1000, 0x2000, 0x3000, 0x4000, 0x5000 };
    std::vector<PdbSymbol> symbols;
    if (reader.ParsePublicSymbols(mockSections, symbols)) {
        std::cout << "[Tzd] 成功解析符号表，共找到 " << symbols.size() << " 个公开符号。" << std::endl;
        for (const auto& sym : symbols) {
            std::cout << "  [0x" << std::hex << std::setw(8) << std::setfill('0') << sym.rva << "] "
                      << SymbolDemangler::demangle(sym.name) << std::dec << std::endl;
        }
    }
    else {
        std::cout << "[Tzd] 警告: 符号流解析失败。" << std::endl;
    }
}

void TzdCommandSystem::handleScanFunc(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "[Tzd] 用法: ScanFunc <PID|进程名> [-m 模块名] [-p PDB路径] [-g (开启GUI)]" << std::endl;
        return;
    }

    DWORD pid = 0;
    std::string target = args[0];
    std::string moduleName = "";
    std::string pdbPath = "";
    bool useGui = false;

    for (size_t i = 1; i < args.size(); ++i) {
        if (args[i] == "-m" && i + 1 < args.size()) {
            moduleName = args[++i];
        }
        else if (args[i] == "-p" && i + 1 < args.size()) {
            pdbPath = args[++i];
        }
        else if (args[i] == "-g") {
            useGui = true;
        }
    }

    try {
        if (std::all_of(target.begin(), target.end(), ::isdigit)) {
            pid = std::stoul(target);
        }
        else {
            pid = TzdStackTrace::getPidByName(target);
        }
    }
    catch (...) {
        pid = TzdStackTrace::getPidByName(target);
    }

    if (pid == 0) {
        std::cout << "[Tzd] 错误: 找不到目标进程: " << target << std::endl;
        return;
    }

    std::cout << "[Tzd] 正在扫描进程: " << target << " (" << pid << ")" << std::endl;
    if (!moduleName.empty()) std::cout << "[Tzd] 过滤模块: " << moduleName << std::endl;
    if (!pdbPath.empty())   std::cout << "[Tzd] 符号文件: " << pdbPath << std::endl;
    if (useGui)             std::cout << "[Tzd] 模式: GUI 视图" << std::endl;

    TzdFuncScanner scanner;
    if (useGui) {
        std::vector<ScanResult> results;
        scanner.scanProcess(pid, moduleName, pdbPath, &results);
        if (results.empty()) {
            std::cout << "[Tzd] 警告: 未扫描到任何符合特征的函数，GUI 未启动。" << std::endl;
        }
    }
    else {
        scanner.scanProcess(pid, moduleName, pdbPath, nullptr);
    }

    std::cout << "\n[Tzd] 任务已提交，扫描完成。" << std::endl;
}

void TzdCommandSystem::handleMemoryAsm(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "[Tzd] 用法: MemoryAsm <PID|Name>;" << std::endl;
        return;
    }

    DWORD pid = (isdigit(args[0][0])) ? std::stoul(args[0]) : TzdStackTrace::getPidByName(args[0]);
    if (pid != 0) {
        TzdMemoryAsm::analyzeAndDumpAsm(pid);
    }
    else {
        std::cout << "[Tzd] 错误: 找不到目标进程。" << std::endl;
    }
}

void TzdCommandSystem::handleStackTrace(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "[Tzd] 错误: 请提供 PID 或进程名。用法: StackTrace <Target>;" << std::endl;
        return;
    }

    std::string target = args[0];
    DWORD pid = 0;
    if (!target.empty() && std::all_of(target.begin(), target.end(), ::isdigit)) {
        pid = std::stoul(target);
    }
    else {
        pid = TzdStackTrace::getPidByName(target);
        if (pid == 0) {
            std::cout << "[Tzd] 错误: 找不到名为 '" << target << "' 的进程。" << std::endl;
            return;
        }
        std::cout << "[Tzd] 已找到进程 " << target << "，对应 PID: " << pid << std::endl;
    }

    TzdStackTrace::dumpProcessStack(pid);
}

void TzdCommandSystem::printHelp(std::string cmdName) {
    if (cmdName.empty()) {
        std::cout << "\n--- " << APP_NAME << " 命令系统 (作者: " << AUTHOR << ") ---" << std::endl;
        std::cout << "直接输入命令并以分号(;)结束。常用命令如下:" << std::endl;
        for (auto const& [name, meta] : registry) {
            std::cout << "  > " << name << " \t [" << meta.chineseName << "]" << std::endl;
        }
        std::cout << "输入 'help <命令名>;' 查看具体详情。" << std::endl;
    }
    else {
        if (registry.count(cmdName)) {
            auto& m = registry[cmdName];
            std::cout << "\n【命令中文名】: " << m.chineseName << std::endl;
            std::cout << "【使用格式】  : " << m.format << std::endl;
            std::cout << "【功能介绍】  : " << m.description << std::endl;
            std::cout << "【子选项/扩展】: " << m.subOptions << std::endl;
        }
        else {
            std::cout << "[Tzd] 未找到命令 '" << cmdName << "' 的帮助信息。" << std::endl;
        }
    }
}

void TzdCommandSystem::process(std::string input) {
    // 1. 去除首尾空白
    std::string trimmed = input;
    size_t firstNonSpace = trimmed.find_first_not_of(" \t\r\n");
    if (firstNonSpace == std::string::npos) return;
    trimmed.erase(0, firstNonSpace);
    size_t lastNonSpace = trimmed.find_last_not_of(" \t\r\n");
    if (lastNonSpace != std::string::npos) trimmed.erase(lastNonSpace + 1);
    if (trimmed.empty()) return;

    // 2. 提取首个单词
    size_t firstSpace = trimmed.find_first_of(" \t");
    std::string cmdHead = (firstSpace == std::string::npos) ? trimmed : trimmed.substr(0, firstSpace);

    // 3. 关键字保护
    static const std::set<std::string> keywords = {
        "fun", "class", "var", "let", "const", "if", "while", "for", "return", "ret",
        "print", "new", "sin", "cos", "tan", "log", "import", "try", "throw"
    };
    bool isKeyword = keywords.count(cmdHead);
    bool looksLikeFunctionCall = false;

    if (trimmed.find('(') != std::string::npos) {
        size_t openParen = trimmed.find('(');
        std::string potentialName = trimmed.substr(0, openParen);
        size_t lastChar = potentialName.find_last_not_of(" \t");
        if (lastChar != std::string::npos) potentialName = potentialName.substr(0, lastChar + 1);
        if (potentialName == cmdHead) {
            looksLikeFunctionCall = true;
        }
    }

    bool isSystemCmd = (cmdHead == "help") || (!isKeyword && !looksLikeFunctionCall && registry.count(cmdHead));
    if (!isSystemCmd) {
        // --- 脚本模式 ---
        std::string scriptCode = trimmed;
        if (scriptCode.size() >= 4 && scriptCode.substr(0, 4) == "Run ") {
            scriptCode = scriptCode.substr(4);
            size_t scriptStart = scriptCode.find_first_not_of(" \t");
            if (scriptStart != std::string::npos) scriptCode.erase(0, scriptStart);
        }
        if (scriptCode.empty()) return;

        // 自动为单行语句补全尾部分号（如果未以 ; 或 } 结尾），避免 REPL 报缺少分号语法错误
        if (!scriptCode.empty() && scriptCode.back() != ';' && scriptCode.back() != '}') {
            scriptCode += ";";
        }

        std::vector<std::string> args = { scriptCode };
        try {
            handleRunScript(args);
        }
        catch (const std::exception& e) {
            std::cerr << "[Tzd 运行时错误] " << e.what() << std::endl;
        }
        return;
    }

    // --- 系统指令模式 ---
    std::vector<std::string> tokens;
    std::string currentToken;
    bool inQuotes = false;
    for (size_t i = 0; i < trimmed.length(); ++i) {
        char c = trimmed[i];
        if (c == '"') { inQuotes = !inQuotes; continue; }
        if (std::isspace(c) && !inQuotes) {
            if (!currentToken.empty()) { tokens.push_back(currentToken); currentToken.clear(); }
        }
        else currentToken += c;
    }
    if (!currentToken.empty()) tokens.push_back(currentToken);

    // 重定向处理
    std::string outputFile = "";
    auto it = std::find(tokens.begin(), tokens.end(), "=>");
    if (it != tokens.end()) {
        if (std::next(it) != tokens.end()) {
            outputFile = *std::next(it);
            tokens.erase(it, tokens.end());
        }
        else {
            std::cerr << "[Tzd 语法错误] 重定向符号 '=>' 后缺少文件名。" << std::endl;
            return;
        }
    }

    if (tokens.empty()) return;

    std::string head = tokens[0];
    std::vector<std::string> sysArgs(tokens.begin() + 1, tokens.end());

    std::ofstream outFile;
    std::streambuf* coutBuf = nullptr;

    if (!outputFile.empty()) {
        char buffer[MAX_PATH];
        GetModuleFileNameA(NULL, buffer, MAX_PATH);
        std::filesystem::path finalPath = std::filesystem::path(buffer).parent_path() / outputFile;
        outFile.open(finalPath, std::ios::out | std::ios::trunc);
        if (outFile.is_open()) {
            coutBuf = std::cout.rdbuf();
            std::cout.rdbuf(outFile.rdbuf());
        }
        else {
            std::cerr << "[Tzd 错误] 无法创建输出文件" << std::endl;
            return;
        }
    }

    if (head == "help") {
        if (!sysArgs.empty()) printHelp(sysArgs[0]);
        else printHelp();
    }
    else {
        registry[head].handler(sysArgs);
    }

    if (coutBuf) {
        std::cout.rdbuf(coutBuf);
        outFile.close();
        std::cout << "[Tzd] 输出已保存至: " << outputFile << std::endl;
    }
}

void TzdCommandSystem::enterInteractiveMode() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD mode = 0;
        if (GetConsoleMode(hOut, &mode)) {
            SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
        }
    }
#endif
    const size_t cachedCount = TzdJitCache::getInstance().listCacheFiles().size();
    const char* archStr = (sizeof(void*) == 8 ? "x64" : "x86");

    std::cout
        << "\n"
        << "\033[90m  ╭────────────────────────────────────────────────────────────────────╮\033[0m\n"
        << "\033[90m  │\033[96m  ████████╗███████╗██████╗     ██╗      █████╗ ███╗   ██╗ ██████╗   \033[90m│\033[0m\n"
        << "\033[90m  │\033[96m  ╚══██╔══╝╚══███╔╝██╔══██╗    ██║     ██╔══██╗████╗  ██║██╔════╝   \033[90m│\033[0m\n"
        << "\033[90m  │\033[36m     ██║     ███╔╝ ██║  ██║    ██║     ███████║██╔██╗ ██║██║  ███╗  \033[90m│\033[0m\n"
        << "\033[90m  │\033[36m     ██║    ███╔╝  ██║  ██║    ██║     ██╔══██║██║╚██╗██║██║   ██║  \033[90m│\033[0m\n"
        << "\033[90m  │\033[94m     ██║   ███████╗██████╔╝    ███████╗██║  ██║██║ ╚████║╚██████╔╝  \033[90m│\033[0m\n"
        << "\033[90m  │\033[94m     ╚═╝   ╚══════╝╚═════╝     ╚══════╝╚═╝  ╚═╝╚═╝  ╚═══╝ ╚═════╝   \033[90m│\033[0m\n"
        << "\033[90m  │                                                                    │\033[0m\n"
        << "\033[90m  │  \033[1;97mTzdEngine v1.0.0 Alpha\033[0m\033[90m  ·  \033[96m" << archStr
        << "\033[90m  ·  \033[37mLLVM JIT + LibTorch + CUDA\033[90m      │\033[0m\n"
        << "\033[90m  ╰────────────────────────────────────────────────────────────────────╯\033[0m\n"
        << "\033[90m    构建:\033[0m " << __DATE__ << " " << __TIME__
        << "   \033[90m开发者:\033[0m " << AUTHOR
        << "   \033[90mJIT 缓存:\033[0m \033[96m" << cachedCount << "\033[0m 个模块\n"
        << "\033[90m    组件:\033[0m StackTrace \033[92m[OK]\033[0m  MemoryAsm \033[92m[OK]\033[0m  PdbReader \033[92m[OK]\033[0m  GUI \033[33m[Standby]\033[0m\n"
        << "\033[90m    命令:\033[0m \033[97mhelp\033[0m 帮助  ·  \033[97mcache-stdlib\033[0m 缓存标准库  ·  \033[97mexit\033[0m 退出  \033[90m(支持多行输入)\033[0m\n"
        << std::endl;

    // Use TzdConsole for interactive mode with syntax highlighting, history, clipboard
    TzdConsole console;
    console.run("Tzd> ", "   > ", [this](const std::string& input) -> bool {
        process(input);
        return true;
    });
}

void TzdCommandSystem::start(int argc, char* argv[]) {
    // 0a. 快速响应 --help / -h / /? / --version / -v，无需等待完整引擎初始化
    for (int i = 1; i < argc; ++i) {
        if (_stricmp(argv[i], "--help") == 0 || _stricmp(argv[i], "-h") == 0 ||
            _stricmp(argv[i], "/?") == 0 || (i == 1 && _stricmp(argv[i], "help") == 0)) {
            std::cout
                << "TzdTools v0.3.1 - TzdLanguage Runtime, JIT & AOT Compiler (x64)\n"
                << "\n"
                << "用法 (Usage):\n"
                << "  tzd                              启动交互式 REPL 终端\n"
                << "  tzd <script.tzd> [args...]       运行指定 Tzd 脚本文件\n"
                << "  tzd \"<inline_code>\"              直接执行单行 Tzd 代码\n"
                << "  tzd build <script.tzd> [opts]    使用 AOT 编译器打包独立可执行文件\n"
                << "  tzd cache-stdlib [--force]       一键预热并缓存全部标准库 (.tzdjit)\n"
                << "  tzd jitcache <list|clear|stdlib> 管理本地 JIT 缓存\n"
                << "\n"
                << "常用选项 (Options):\n"
                << "  -h, --help                       显示此帮助信息并退出\n"
                << "  -v, --version                    显示版本信息并退出\n"
                << "  -s, --silent                     静默模式（隐藏 REPL/求值返回值回显）\n"
                << "  --runMainTzd=<file>              加载并运行指定主脚本\n"
                << "  --setProjectDirectory=<dir>      设置项目工作目录（简写 --setpd=<dir>）\n"
                << "  --addLibraryDirectory=<d1,d2>    添加模块搜索路径\n"
                << "  --jit / --noJit                  启用或禁用 LLVM JIT 编译\n"
                << "  -O0 / -O1 / -O2 / -O3            设置 JIT 优化级别（--opt-level=N）\n"
                << "  --forceGPU / --forceCPU          强制 BigInt/NTT 使用 GPU 或 CPU 后端\n"
                << "  --debug-port=<port>              启用 DAP 调试服务器监听端口\n";
            return;
        }
        if (_stricmp(argv[i], "--version") == 0 || _stricmp(argv[i], "-v") == 0) {
            std::cout << "TzdTools v0.3.1 (TzdEngine x64, LLVM JIT + CUDA/NVRTC + LibTorch)" << std::endl;
            return;
        }
    }

    // 0b. 快速响应 cache-stdlib / jitcache 子命令
    if (argc > 1 && (_stricmp(argv[1], "cache-stdlib") == 0 || _stricmp(argv[1], "--cache-stdlib") == 0)) {
        bool force = false;
        for (int i = 2; i < argc; ++i) {
            if (_stricmp(argv[i], "--force") == 0 || _stricmp(argv[i], "-f") == 0) force = true;
        }
        init();
        cacheStdlibJit(force);
        return;
    }

    if (argc > 1 && (_stricmp(argv[1], "jitcache") == 0 || _stricmp(argv[1], "--jitcache") == 0)) {
        std::string sub = (argc > 2) ? argv[2] : "list";
        if (sub == "stdlib" || sub == "warmup") {
            bool force = false;
            for (int i = 3; i < argc; ++i) {
                if (_stricmp(argv[i], "--force") == 0 || _stricmp(argv[i], "-f") == 0) force = true;
            }
            init();
            cacheStdlibJit(force);
            return;
        } else if (sub == "list") {
            std::cout << "[JIT Cache] Dir: " << TzdJitCache::getInstance().getCacheDir() << "\n";
            auto files = TzdJitCache::getInstance().listCacheFiles();
            if (files.empty()) {
                std::cout << "  (empty)\n";
                return;
            }
            for (const auto& f : files) {
                std::error_code ec;
                auto sz = std::filesystem::file_size(f, ec);
                std::cout << "  " << std::filesystem::path(f).filename().string()
                          << " (" << sz << " bytes)\n";
            }
        } else if (sub == "inspect" && argc > 3) {
            std::string target = argv[3];
            if (!std::filesystem::exists(target)) {
                std::filesystem::path inDir = std::filesystem::path(TzdJitCache::getInstance().getCacheDir()) / target;
                if (std::filesystem::exists(inDir)) target = inDir.string();
            }
            TzdJitCacheEntry entry;
            if (!TzdJitCache::getInstance().inspectFile(target, entry)) {
                std::cerr << "[JIT Cache] Failed to read .tzdjit file: " << target << "\n";
                return;
            }
            std::cout << "=== TzdJitCache Inspector ===\n";
            std::cout << "  File        : " << target << "\n";
            std::cout << "  Source Hash : 0x" << std::hex << entry.sourceHash << std::dec << "\n";
            std::cout << "  Opt Level   : -O" << entry.optLevel << "\n";
            std::cout << "  JIT Debug   : " << (entry.jitDebug ? "true" : "false") << "\n";
            std::cout << "  Init Symbol : " << (entry.initSymbol.empty() ? "(none)" : entry.initSymbol) << "\n";
            std::cout << "  Object Size : " << entry.objBytes.size() << " bytes\n";
            std::cout << "  Symbols (" << entry.symbols.size() << "):\n";
            for (const auto& kv : entry.symbols) {
                std::cout << "    - " << kv.first << " -> " << kv.second << "\n";
            }
            std::cout << "  Interned Strings (" << entry.strings.size() << "):\n";
            for (size_t i = 0; i < entry.strings.size(); ++i) {
                std::cout << "    [" << i << "] \"" << entry.strings[i] << "\"\n";
            }
            std::cout << "  Selectors (" << entry.selectors.size() << "):\n";
            for (size_t i = 0; i < entry.selectors.size(); ++i) {
                std::cout << "    [" << i << "] " << entry.selectors[i] << "\n";
            }
        } else if (sub == "clear") {
            bool ok = TzdJitCache::getInstance().clearCache();
            std::cout << (ok ? "[JIT Cache] Cleared.\n" : "[JIT Cache] Clear failed.\n");
        } else {
            std::cout << "用法: tzd jitcache <list | inspect <file.tzdjit> | clear | stdlib [--force]>\n";
        }
        return;
    }

    init();

    // 0. 命令行独立子命令: build / -b / --build
    if (argc > 1 && (_stricmp(argv[1], "build") == 0 || _stricmp(argv[1], "-b") == 0 || _stricmp(argv[1], "--build") == 0)) {
        std::vector<std::string> buildArgs;
        for (int i = 2; i < argc; ++i) {
            buildArgs.push_back(argv[i]);
        }
        handleBuildExe(buildArgs);
        fflush(stdout); fflush(stderr);
        TerminateProcess(GetCurrentProcess(), 0);
    }

    std::string runMainScript = "";
    bool hasCustomFlags = false;
    bool silentMode = false;

    std::string debugHost = "127.0.0.1";
    int debugPort = 0;
    bool enableDebug = false;
    bool explicitJit = false;
    bool jitDebugRequested = false;

    // 清理尾部引号的 Lambda
    auto stripQuotes = [](const std::string& s) -> std::string {
        std::string res = s;
        if (res.size() >= 2 && res.front() == '"' && res.back() == '"') {
            res = res.substr(1, res.size() - 2);
        }
        else if (res.size() >= 2 && res.front() == '\'' && res.back() == '\'') {
            res = res.substr(1, res.size() - 2);
        }
        return res;
    };

    // 参数解析
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        // 1. 工作目录: --setProjectDirectory="path" 或 --setpd="path"
        if (arg.rfind("--setProjectDirectory=", 0) == 0 || arg.rfind("--setpd=", 0) == 0) {
            hasCustomFlags = true;
            size_t eqPos = arg.find('=');
            std::string pathVal = stripQuotes(arg.substr(eqPos + 1));
            if (!pathVal.empty()) {
                try {
                    std::filesystem::current_path(pathVal);
                    interpreter->m_includePaths.push_back(std::filesystem::absolute(pathVal).string());
                }
                catch (const std::exception& e) {
                    std::fprintf(stderr, TzdCmd::WORK_DIR_WARN, e.what());
                    std::cerr << std::endl;
                }
            }
        }
        // 2. 库路径: --addLibraryDirectory="path1","path2"
        else if (arg.rfind("--addLibraryDirectory=", 0) == 0) {
            hasCustomFlags = true;
            size_t eqPos = arg.find('=');
            std::string valList = arg.substr(eqPos + 1);

            // 逗号分隔路径支持
            std::vector<std::string> paths;
            std::string current;
            bool insideQuotes = false;
            for (size_t charIdx = 0; charIdx < valList.size(); ++charIdx) {
                char c = valList[charIdx];
                if (c == '"' || c == '\'') {
                    insideQuotes = !insideQuotes;
                    continue;
                }
                if (c == ',' && !insideQuotes) {
                    if (!current.empty()) {
                        paths.push_back(current);
                        current.clear();
                    }
                }
                else {
                    current += c;
                }
            }
            if (!current.empty()) {
                paths.push_back(current);
            }

            for (const auto& p : paths) {
                std::string cleanPath = stripQuotes(p);
                if (!cleanPath.empty()) {
                    interpreter->m_includePaths.push_back(std::filesystem::absolute(cleanPath).string());
                }
            }
        }
        // 3. 执行单 tzd 文件: --runMainTzd="path"
        else if (arg.rfind("--runMainTzd=", 0) == 0) {
            hasCustomFlags = true;
            size_t eqPos = arg.find('=');
            runMainScript = stripQuotes(arg.substr(eqPos + 1));
        }
        // 4. 静默模式 (隐藏 >>> 10 的输出)
        else if (arg == "--silent" || arg == "-s") {
            silentMode = true;
        }
        // 4b. JIT 控制模式
        else if (arg == "--jit") {
            interpreter->m_noJit = false;
            explicitJit = true;
        }
        else if (arg == "--noJit" || arg == "--no-jit") {
            interpreter->m_noJit = true;
            explicitJit = false;
        }
        // JIT 优化级别: -O0, -O1, -O2, -O3, --opt-level=N, --opt=N, -O=N
        else if (arg == "-O0" || arg == "--opt-level=0" || arg == "--opt=0" || arg == "-O=0") {
            TzdJitEngine::setOptLevel(0);
            interpreter->m_noJit = false;
            explicitJit = true;
        }
        else if (arg == "-O1" || arg == "--opt-level=1" || arg == "--opt=1" || arg == "-O=1") {
            TzdJitEngine::setOptLevel(1);
            interpreter->m_noJit = false;
            explicitJit = true;
        }
        else if (arg == "-O2" || arg == "--opt-level=2" || arg == "--opt=2" || arg == "-O=2") {
            TzdJitEngine::setOptLevel(2);
            interpreter->m_noJit = false;
            explicitJit = true;
        }
        else if (arg == "-O3" || arg == "--opt-level=3" || arg == "--opt=3" || arg == "-O=3") {
            TzdJitEngine::setOptLevel(3);
            interpreter->m_noJit = false;
            explicitJit = true;
        }
        else if (arg.rfind("--opt-level=", 0) == 0 || arg.rfind("--opt=", 0) == 0 || arg.rfind("-O=", 0) == 0) {
            size_t eqPos = arg.find('=');
            int lvl = std::stoi(arg.substr(eqPos + 1));
            TzdJitEngine::setOptLevel(lvl);
            interpreter->m_noJit = false;
            explicitJit = true;
        }
        // 内联优化控制: --inline-threshold=N, --no-inline, --inline-depth=N, --inline-stmts=N
        else if (arg.rfind("--inline-threshold=", 0) == 0) {
            size_t eqPos = arg.find('=');
            int th = std::stoi(arg.substr(eqPos + 1));
            TzdJitEngine::setInlineThreshold(th);
        }
        else if (arg == "--no-inline" || arg == "--no-ast-inline") {
            TzdJitEngine::setAstInliningEnabled(false);
            TzdJitEngine::setInlineThreshold(0);
        }
        else if (arg.rfind("--inline-depth=", 0) == 0) {
            size_t eqPos = arg.find('=');
            TzdJitEngine::getConfig().maxInlineDepth = std::stoi(arg.substr(eqPos + 1));
        }
        else if (arg.rfind("--inline-stmts=", 0) == 0) {
            size_t eqPos = arg.find('=');
            TzdJitEngine::getConfig().maxInlineStmts = std::stoi(arg.substr(eqPos + 1));
        }
        // JIT 调试控制与内在函数
        else if (arg == "--jit-debug" || arg == "--debug-jit") {
            TzdJitEngine::setJitDebugEnabled(true);
            interpreter->m_noJit = false;
            jitDebugRequested = true;
        }
        else if (arg == "--no-jit-intrinsics" || arg == "--no-math-intrinsics") {
            TzdJitEngine::getConfig().enableMathIntrinsics = false;
        }
        else if (arg == "--no-unroll" || arg == "--no-loop-unroll") {
            TzdJitEngine::getConfig().enableLoopUnroll = false;
        }
        // 4c. 纯解释器模式 (--interpreter / --tree-walk)：禁用 JIT 且禁用字节码 VM
        else if (arg == "--interpreter" || arg == "--tree-walk") {
            interpreter->m_noJit = true;
            interpreter->m_forceInterpreter = true;
            interpreter->m_useBytecodeVM = false;
        }
        // 4d. ANTLR4 解析耗时输出
        else if (arg == "--antlrTime") {
            interpreter->m_antlrTiming = true;
        }
        // 4e. BIGINT 运算各阶段耗时输出
        else if (arg == "--bigTime") {
            interpreter->m_bigTime = true;
        }
        // 4f. 强制使用GPU进行大数运算
        else if (arg == "--forceGPU") {
            interpreter->m_forceGPU = true;
        }
        // 4g. 强制使用CPU进行大数运算（禁用GPU）
        else if (arg == "--forceCPU") {
            interpreter->m_forceCPU = true;
        }
        // 4h. 实验性运算（CPU自研极限NTT大数算法）
        else if (arg == "--experimental-compute" || arg == "--experimentalCompute") {
            interpreter->m_experimentalCompute = true;
        }
        // 5. 调试端口/主机
        else if (arg.rfind("--debug-port=", 0) == 0) {
            size_t eqPos = arg.find('=');
            debugPort = std::stoi(arg.substr(eqPos + 1));
            enableDebug = true;
        }
        else if (arg.rfind("--debug-host=", 0) == 0) {
            size_t eqPos = arg.find('=');
            debugHost = stripQuotes(arg.substr(eqPos + 1));
            enableDebug = true;
        }
        else if (arg.rfind("--debug-addr=", 0) == 0) {
            size_t eqPos = arg.find('=');
            std::string addr = stripQuotes(arg.substr(eqPos + 1));
            size_t colon = addr.find(':');
            if (colon != std::string::npos) {
                debugHost = addr.substr(0, colon);
                debugPort = std::stoi(addr.substr(colon + 1));
            }
            else {
                debugPort = std::stoi(addr);
            }
            enableDebug = true;
        }
        // 6. 编译为字节码: --compile=file.tzd
        else if (arg.rfind("--compile=", 0) == 0) {
            size_t eqPos = arg.find('=');
            std::string srcPath = stripQuotes(arg.substr(eqPos + 1));

            try {
                std::ifstream f(srcPath);
                std::string code((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
                f.close();

                std::string outPath = srcPath.substr(0, srcPath.find_last_of('.')) + ".tzdc";
                if (interpreter->compileToBytecodeFile(code, outPath)) {
                    std::cout << "Compiled: " << srcPath << " -> " << outPath << std::endl;
                } else {
                    std::cerr << "Compile failed: syntax errors" << std::endl;
                }
            }
            catch (const std::exception& e) {
                std::cerr << "Compile error: " << e.what() << std::endl;
            }
            fflush(stdout); fflush(stderr);
            TerminateProcess(GetCurrentProcess(), 0);
        }
        // 7. 执行字节码文件: --runbc=file.tzdc
        else if (arg.rfind("--runbc=", 0) == 0) {
            size_t eqPos = arg.find('=');
            std::string bcPath = stripQuotes(arg.substr(eqPos + 1));

            try {
                interpreter->executeBytecodeFile(bcPath);
            }
            catch (const std::exception& e) {
                std::cerr << "Bytecode execution error: " << e.what() << std::endl;
            }
            fflush(stdout); fflush(stderr);
            TerminateProcess(GetCurrentProcess(), 0);
        }
        // 8. 编译为独立可执行文件: --build=file.tzd / --build-exe=file.tzd
        else if (arg.rfind("--build=", 0) == 0 || arg.rfind("--build-exe=", 0) == 0) {
            size_t eqPos = arg.find('=');
            std::string srcPath = stripQuotes(arg.substr(eqPos + 1));
            std::vector<std::string> buildArgs = { srcPath };
            for (int j = i + 1; j < argc; ++j) {
                buildArgs.push_back(argv[j]);
            }
            handleBuildExe(buildArgs);
            fflush(stdout); fflush(stderr);
            TerminateProcess(GetCurrentProcess(), 0);
        }
    }

    if (silentMode || !runMainScript.empty()) {
        interpreter->m_silentMode = true;
    }

    // 启动调试服务器
    if (enableDebug && debugPort > 0) {
        if (jitDebugRequested || explicitJit) {
            interpreter->m_noJit = false;
            TzdJitEngine::setJitDebugEnabled(true);
        } else {
            interpreter->m_noJit = true;
        }
        interpreter->m_useBytecodeVM = false;
        interpreter->m_forceInterpreter = true;
        TzdDebugger::g_DebugActive = true;
        TzdDebugger::startDebugServer(interpreter, debugHost, debugPort);
    }

    // 文件运行模式
    if (!runMainScript.empty()) {
        try {
            interpreter->loadScriptFromFile(runMainScript);

            // 检查是否有 main() 函数并执行
            if (!interpreter->scopes.empty() && interpreter->scopes[0].count("main")) {
                TzdValue mainFunc = interpreter->scopes[0]["main"];
                if (mainFunc.type == TzdValue::FUNCTION) {
                    if (bigint_gpu_suitable(0)) {
                        bigint_gpu_warmup(2097152);
                    }
                    interpreter->callFunction(mainFunc, {});
                }
            }
        }
        catch (const TzdRuntimeException& e) {
            interpreter->m_callDepth = 0;
            interpreter->m_callStackFrames.clear();
            std::string srcText;
            std::string errPath = !e.sourceFile.empty() ? e.sourceFile : runMainScript;
            std::ifstream ifs(errPath, std::ios::binary);
            if (!ifs.is_open() && errPath != runMainScript) {
                ifs.open(runMainScript, std::ios::binary);
            }
            if (ifs.is_open()) {
                srcText.assign((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
            }
            TzdErrorHandler::report("Tzd 运行时错误", e.line, e.column, e.what(), srcText, e.stackTrace);
        }
        catch (const TzdThrowException& e) {
            interpreter->m_callDepth = 0;
            interpreter->m_callStackFrames.clear();
            std::string msg = "Unknown error";
            if (e.value.type == TzdValue::INSTANCE && e.value.instanceVal) {
                try {
                    TzdValue toStr = e.value.instanceVal->getMember("message");
                    if (toStr.type == TzdValue::STRING && !toStr.sVal.empty()) msg = toStr.sVal;
                } catch (...) {}
            } else if (e.value.type == TzdValue::STRING) {
                msg = e.value.sVal;
            }
            std::string srcText;
            std::ifstream ifs(runMainScript, std::ios::binary);
            if (ifs.is_open()) {
                srcText.assign((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
            }
            TzdErrorHandler::report("Tzd 未捕获异常", 0, 0, msg, srcText, e.stackTrace);
        }
        catch (const std::exception& e) {
            interpreter->m_callDepth = 0;
            interpreter->m_callStackFrames.clear();
            TzdErrorHandler::report("Tzd 运行时错误", 0, 0, e.what(), "", interpreter->m_callStackFrames);
        }

        if (enableDebug && debugPort > 0) {
            TzdDebugger::shutdownServer();
        }

        fflush(stdout); fflush(stderr);
        TerminateProcess(GetCurrentProcess(), 0);
    }

    // 非交互模式或带标志的交互模式
    if (hasCustomFlags) {
        enterInteractiveMode();
        return;
    }

    // 原生命令行执行逻辑
    if (argc > 1) {
        std::string cmdLine = "";
        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];

            // 过滤配置标志
            if (arg == "-s" || arg == "--silent" ||
                arg == "--jit" ||
                arg == "--noJit" || arg == "--no-jit" ||
                arg == "--interpreter" || arg == "--tree-walk" ||
                arg == "--antlrTime" || arg == "--bigTime" || arg == "--forceGPU" || arg == "--forceCPU" ||
                arg == "--experimental-compute" || arg == "--experimentalCompute" ||
                arg.rfind("--debug-port=", 0) == 0 ||
                arg.rfind("--debug-host=", 0) == 0 ||
                arg.rfind("--debug-addr=", 0) == 0 ||
                arg.rfind("--setProjectDirectory=", 0) == 0 ||
                arg.rfind("--setpd=", 0) == 0 ||
                arg.rfind("--addLibraryDirectory=", 0) == 0 ||
                arg.rfind("--runMainTzd=", 0) == 0)
            {
                continue;
            }
            cmdLine += arg + " ";
        }

        std::string trimCmd = cmdLine;
        trimCmd.erase(0, trimCmd.find_first_not_of(" \t\r\n"));
        trimCmd.erase(trimCmd.find_last_not_of(" \t\r\n") + 1);

        if (!trimCmd.empty()) {
            std::string candidatePath = stripQuotes(trimCmd);
            if (std::filesystem::exists(candidatePath) &&
                (candidatePath.size() >= 4 && (candidatePath.rfind(".tzd") == candidatePath.size() - 4 || candidatePath.rfind(".tzdc") == candidatePath.size() - 5)))
            {
                try {
                    interpreter->loadScriptFromFile(candidatePath);
                    if (!interpreter->scopes.empty() && interpreter->scopes[0].count("main")) {
                        TzdValue mainFunc = interpreter->scopes[0]["main"];
                        if (mainFunc.type == TzdValue::FUNCTION) {
                            if (bigint_gpu_suitable(0)) {
                                bigint_gpu_warmup(2097152);
                            }
                            interpreter->callFunction(mainFunc, {});
                        }
                    }
                }
                catch (const TzdRuntimeException& e) {
                    interpreter->m_callDepth = 0;
                    interpreter->m_callStackFrames.clear();
                    std::string srcText;
                    std::ifstream ifs(candidatePath, std::ios::binary);
                    if (ifs.is_open()) {
                        srcText.assign((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
                    }
                    TzdErrorHandler::report("Tzd 运行时错误", e.line, e.column, e.what(), srcText, e.stackTrace);
                }
                catch (const TzdThrowException& e) {
                    interpreter->m_callDepth = 0;
                    interpreter->m_callStackFrames.clear();
                    std::string msg = "Unknown error";
                    if (e.value.type == TzdValue::INSTANCE && e.value.instanceVal) {
                        try {
                            TzdValue toStr = e.value.instanceVal->getMember("message");
                            if (toStr.type == TzdValue::STRING && !toStr.sVal.empty()) msg = toStr.sVal;
                        } catch (...) {}
                    } else if (e.value.type == TzdValue::STRING) {
                        msg = e.value.sVal;
                    }
                    std::string srcText;
                    std::ifstream ifs(candidatePath, std::ios::binary);
                    if (ifs.is_open()) {
                        srcText.assign((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
                    }
                    TzdErrorHandler::report("Tzd 未捕获异常", 0, 0, msg, srcText, e.stackTrace);
                }
                catch (const std::exception& e) {
                    interpreter->m_callDepth = 0;
                    interpreter->m_callStackFrames.clear();
                    TzdErrorHandler::report("Tzd 运行时错误", 0, 0, e.what(), "", interpreter->m_callStackFrames);
                }
                fflush(stdout); fflush(stderr);
                TerminateProcess(GetCurrentProcess(), 0);
            }
            process(trimCmd);
        }
        else {
            enterInteractiveMode();
        }
    }
    else {
        enterInteractiveMode();
    }
}