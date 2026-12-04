// Prevent Windows min/max macros from breaking STL headers
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
// Prevent <experimental/coroutine> static_assert in C++20 mode.
// The cppcoro library (from vcpkg) uses std::experimental::coroutine_handle
// which triggers a hard error in MSVC C++20 mode. We skip the experimental
// header and create a compatibility alias to the C++20 std::coroutine_handle.
#ifndef _EXPERIMENTAL_COROUTINE_
#define _EXPERIMENTAL_COROUTINE_
#endif
#include <coroutine>
// Compatibility alias: map std::experimental::coroutine_handle to std::coroutine_handle
namespace std
{
    namespace experimental
    {
        template <typename T = void>
        using coroutine_handle = std::coroutine_handle<T>;
        using suspend_always = std::suspend_always;
        using suspend_never = std::suspend_never;
    }
}
#endif

#include "../Res/TzdStrings.h"
#include "../src/TzdProgressBar.h"

#include "fintamath/expressions/Expression.hpp"
#include "fintamath/expressions/ExpressionFunctions.hpp"
#include "fintamath/literals/Variable.hpp"
#include "fintamath/literals/constants/E.hpp"
#include "fintamath/numbers/Real.hpp"

#include "TzdNativeModule.h"
#include "TzdNetModule.h"
#include "TzdGlModule.h"
#include "TzdUiModule.h"
#include "TzdCryptoModule.h"
#include "TzdSysModule.h"
#include "../src/TzdGpuJit.h"
#include "../src/TzdPolicy.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <immintrin.h>
#include <algorithm>
#include <chrono>
#include <thread>
#include <ctime>
#include <filesystem>
#include <set>
#include <vector>
#include <map>
#include <unordered_map>
#include <thread>
#include <mutex>
#include <random>
#include <regex>
#include <cmath>
#include <limits>

#include "TzdInterpreter.h"
#include "TzdOop.h"
#include "../src/TzdDynamicCompressor.h"
#include "TzdThreadManager.h"
#ifdef WITH_LIBTORCH
#include "TzdPyTorch.h"
#endif

namespace fs = std::filesystem;

static double valToDouble(const TzdValue &v);

static std::shared_ptr<TzdThreading::ThreadControlBlock> resolveTcbFromArg(const TzdValue& arg) {
    if (arg.type == TzdValue::POINTER && arg.ptrVal) {
        auto* raw = (TzdThreading::ThreadControlBlock*)arg.ptrVal;
        return TzdThreading::TzdThreadManager::instance().getThread(raw->id);
    }
    uint64_t id = (uint64_t)valToDouble(arg);
    if (id > 0) {
        return TzdThreading::TzdThreadManager::instance().getThread(id);
    }
    return nullptr;
}

TzdValue sys_thread_create(const std::vector<TzdValue> &args)
{
    if (args.empty() || (args[0].type != TzdValue::FUNCTION && args[0].type != TzdValue::NATIVE_FUNCTION))
    {
        return TzdValue::Error("Thread create requires a function target.");
    }
    std::vector<TzdValue> threadArgs;
    if (args.size() > 1 && args[1].type == TzdValue::ARRAY) {
        threadArgs = args[1].arrVal;
    }
    std::string name = "";
    if (args.size() > 2 && args[2].type == TzdValue::STRING) {
        name = args[2].sVal;
    }
    auto tcb = TzdThreading::TzdThreadManager::instance().createThread(args[0], threadArgs, name, g_CurrentInterpreter);
    if (!tcb) return TzdValue::Error("Failed to create thread.");
    TzdValue ret((void*)tcb.get());
    ret.dVal = (double)tcb->id;
    ret.lVal = (long long)tcb->id;
    return ret;
}

TzdValue sys_thread_start(const std::vector<TzdValue> &args)
{
    if (args.empty()) {
        return TzdValue::Error("Thread start requires a target function or thread ID.");
    }

    if (args[0].type == TzdValue::FUNCTION || args[0].type == TzdValue::NATIVE_FUNCTION) {
        std::vector<TzdValue> threadArgs;
        if (args.size() > 1 && args[1].type == TzdValue::ARRAY) {
            threadArgs = args[1].arrVal;
        }
        std::string name = "";
        if (args.size() > 2 && args[2].type == TzdValue::STRING) {
            name = args[2].sVal;
        }
        auto tcb = TzdThreading::TzdThreadManager::instance().createThread(args[0], threadArgs, name, g_CurrentInterpreter);
        if (!tcb) return TzdValue::Error("Failed to create thread.");
        TzdThreading::TzdThreadManager::instance().startThread(tcb);
        TzdValue ret((void*)tcb.get());
        ret.dVal = (double)tcb->id;
        ret.lVal = (long long)tcb->id;
        return ret;
    }

    auto tcb = resolveTcbFromArg(args[0]);
    if (!tcb) {
        return TzdValue::Error("Invalid thread handle or ID.");
    }
    bool ok = TzdThreading::TzdThreadManager::instance().startThread(tcb);
    return TzdValue(ok);
}

TzdValue sys_thread_join(const std::vector<TzdValue> &args)
{
    if (args.empty()) return TzdValue(false);
    auto tcb = resolveTcbFromArg(args[0]);
    if (!tcb) return TzdValue(false);

    int64_t timeoutMs = -1;
    if (args.size() > 1) {
        timeoutMs = (int64_t)valToDouble(args[1]);
    }
    return TzdValue(tcb->join(timeoutMs));
}

TzdValue sys_thread_detach(const std::vector<TzdValue> &args)
{
    if (args.empty()) return TzdValue(false);
    auto tcb = resolveTcbFromArg(args[0]);
    if (!tcb) return TzdValue(false);
    tcb->detach();
    return TzdValue(true);
}

// --- ???????????? ---
std::string TzdNativeModule::AnsiToUtf8(const std::string &str)
{
#ifdef _WIN32
    int nwLen = MultiByteToWideChar(CP_ACP, 0, str.c_str(), -1, NULL, 0);
    if (nwLen <= 0)
        return str;
    std::wstring wstr(nwLen, 0);
    MultiByteToWideChar(CP_ACP, 0, str.c_str(), -1, &wstr[0], nwLen);
    int nLen = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, NULL, 0, NULL, NULL);
    if (nLen <= 0)
        return str;
    std::string ret(nLen - 1, 0);
    WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, &ret[0], nLen, NULL, NULL);
    return ret;
#else
    return str;
#endif
}

static double valToDouble(const TzdValue &v)
{
    switch (v.type)
    {
    case TzdValue::DOUBLE:
    case TzdValue::FLOAT:
        return v.dVal;
    case TzdValue::LONG:
    case TzdValue::INT:
    case TzdValue::SHORT:
    case TzdValue::SBYTE:
        return (double)v.lVal;
    case TzdValue::ULONG:
    case TzdValue::UINT:
    case TzdValue::BYTE:
        return (double)v.ulVal;
    case TzdValue::BOOL:
        return v.bVal ? 1.0 : 0.0;
    case TzdValue::STRING:
    case TzdValue::BIGINT:
    case TzdValue::BIGFLOAT:
        try
        {
            return std::stod(v.sVal);
        }
        catch (...)
        {
            return 0.0;
        }
    case TzdValue::RATIONAL:
        try
        {
            auto pos = v.sVal.find('/');
            if (pos != std::string::npos)
            {
                double num = std::stod(v.sVal.substr(0, pos));
                double den = std::stod(v.sVal.substr(pos + 1));
                return den != 0.0 ? num / den : 0.0;
            }
            return std::stod(v.sVal);
        }
        catch (...)
        {
            return 0.0;
        }
    case TzdValue::INSTANCE:
        if (v.instanceVal && v.instanceVal->definition && v.instanceVal->definition->findField("val"))
        {
            try
            {
                auto fVal = v.instanceVal->getMember("val");
                if (fVal.type != TzdValue::NONE && fVal.type != TzdValue::INSTANCE)
                {
                    return valToDouble(fVal);
                }
            }
            catch (...)
            {
            }
        }
        return 0.0;
    default:
        return 0.0;
    }
}

// ?????????????????????? double ??????????????? 0.33333 -> 1/3 ??????
static std::string doubleToFractionStr(double val, double tolerance = 1e-5)
{
    if (std::isnan(val))
        return "NaN";
    if (std::isinf(val))
        return "Infinity";

    bool negative = val < 0;
    if (negative)
        val = -val;

    long long h1 = 1, h2 = 0, k1 = 0, k2 = 1;
    double b = val;

    for (int i = 0; i < 15; ++i)
    {
        long long a = (long long)std::floor(b);
        long long aux_h = h1;
        h1 = a * h1 + h2;
        h2 = aux_h;
        long long aux_k = k1;
        k1 = a * k1 + k2;
        k2 = aux_k;

        if (k1 == 0)
            break;
        if (std::abs(val - (double)h1 / k1) <= tolerance)
            break;

        double diff = b - a;
        if (std::abs(diff) < 1e-7)
            break;
        b = 1.0 / diff;
    }

    if (k1 == 0)
        return "0/1";
    long long final_num = negative ? -h1 : h1;
    if (k1 == 1)
        return std::to_string(final_num);
    return std::to_string(final_num) + "/" + std::to_string(k1);
}

// --- ?????Eigen ??? ---
Eigen::MatrixXd TzdNativeModule::toEigen(const TzdValue &arr)
{
    if (arr.type != TzdValue::ARRAY || arr.arrVal.empty())
        return Eigen::MatrixXd(0, 0);
    int rows = (int)arr.arrVal.size();
    int cols = (arr.arrVal[0].type == TzdValue::ARRAY) ? (int)arr.arrVal[0].arrVal.size() : 1;
    Eigen::MatrixXd mat(rows, cols);
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < cols; ++j)
        {
            if (arr.arrVal[i].type == TzdValue::ARRAY)
                mat(i, j) = (j < (int)arr.arrVal[i].arrVal.size()) ? valToDouble(arr.arrVal[i].arrVal[j]) : 0.0;
            else
                mat(i, j) = (j == 0) ? valToDouble(arr.arrVal[i]) : 0.0;
        }
    }
    return mat;
}

TzdValue TzdNativeModule::fromEigen(const Eigen::MatrixXd &mat)
{
    std::vector<TzdValue> resRows;
    for (int i = 0; i < mat.rows(); ++i)
    {
        std::vector<TzdValue> rowElements;
        for (int j = 0; j < mat.cols(); ++j)
            rowElements.push_back(TzdValue(mat(i, j)));
        resRows.push_back(TzdValue(rowElements));
    }
    return TzdValue(resRows);
}

// --- ????? ---
void TzdNativeModule::init(TzdInterpreter *interp)
{
    regInterpreterState(interp);
    regMath(interp);
    regMatrix(interp);
    regSystem(interp);
    regRuntime(interp);
    regIO(interp);
    regPlot(interp);
    regString(interp);
    regArray(interp);
    regJson(interp);
    regFileSystem(interp);
    regConv(interp);
    regExtraMath(interp);
    regExtended(interp);
    regHardware(interp);
    regBenchmark(interp);
    regEncoding(interp);
    regByteBuffer(interp);
    regGpu(interp);
    regProgress(interp);
    TzdNetModule::init(interp);
    TzdGlModule::init(interp);
    TzdUiModule::init(interp);
    TzdCryptoModule::init(interp);
    TzdSysModule::init(interp);
#ifdef WITH_LIBTORCH
    TzdPyTorch::init(interp);
#endif
    interp->addIncludePath("stdlib");
}

void TzdNativeModule::regMatrix(TzdInterpreter *interp)
{
    auto reg = [&](std::string name, TzdValue::NativeFuncType f)
    {
        TzdValue v(f);
        v.name = name;
        interp->setGlobalVariable(name, v);
    };
    reg("identity", [](auto args)
        { return fromEigen(Eigen::MatrixXd::Identity(args.empty() ? 1 : (int)valToDouble(args[0]), args.empty() ? 1 : (int)valToDouble(args[0]))); });
    reg("zeros", [](auto args)
        { return fromEigen(Eigen::MatrixXd::Zero((int)valToDouble(args[0]), args.size() > 1 ? (int)valToDouble(args[0]) : (int)valToDouble(args[0]))); });
    reg("ones", [](auto args)
        { return fromEigen(Eigen::MatrixXd::Ones((int)valToDouble(args[0]), args.size() > 1 ? (int)valToDouble(args[0]) : (int)valToDouble(args[0]))); });
    reg("matrixMul", [](auto args)
        { return (args.size() < 2) ? TzdValue("Error") : fromEigen(toEigen(args[0]) * toEigen(args[1])); });
    reg("transpose", [](auto args)
        { return args.empty() ? TzdValue() : fromEigen(toEigen(args[0]).transpose()); });
    reg("inverse", [](auto args)
        { auto m = toEigen(args[0]); return (m.rows() == m.cols()) ? fromEigen(m.inverse()) : TzdValue("Error: Not square"); });
    reg("det", [](auto args)
        { return TzdValue(toEigen(args[0]).determinant()); });
    reg("trace", [](auto args)
        { return TzdValue(toEigen(args[0]).trace()); });
    reg("rank", [](auto args)
        { return TzdValue((double)toEigen(args[0]).fullPivLu().rank()); });
    reg("solve", [](auto args)
        { return (args.size() < 2) ? TzdValue() : fromEigen(toEigen(args[0]).colPivHouseholderQr().solve(toEigen(args[1]))); });
    reg("norm", [](auto args)
        { return TzdValue(toEigen(args[0]).norm()); });
    reg("dot", [](auto args)
        { if (args.size() < 2) return TzdValue(0.0); return TzdValue(toEigen(args[0]).col(0).dot(toEigen(args[1]).col(0))); });
    reg("reshape", [](auto args)
        {
        if (args.size() < 3) return TzdValue("Error");
        Eigen::MatrixXd m = toEigen(args[0]);
        int r = (int)valToDouble(args[1]), c = (int)valToDouble(args[2]);
        if (r * c != m.size()) return TzdValue("Error: Size mismatch");
        m.resize(r, c); return fromEigen(m); });
}

// --- 1. ????????????????????? ---
void TzdNativeModule::regInterpreterState(TzdInterpreter *interp)
{
    auto reg = [&](std::string name, TzdValue::NativeFuncType f)
    {
        TzdValue v(f);
        v.name = name;
        interp->setGlobalVariable(name, v);
    };

    reg("addIncludePath", [interp](auto args)
        {
        if (!args.empty()) interp->addIncludePath(args[0].sVal);
        return TzdValue(); });

    reg("getScriptPath", [interp](auto args)
        {
        if (interp->m_scriptPathStack.empty()) return TzdValue("memory");
        return TzdValue(interp->m_scriptPathStack.back().string()); });

    reg("getScriptDir", [interp](auto args)
        {
        if (interp->m_scriptPathStack.empty()) return TzdValue(".");
        return TzdValue(interp->m_scriptPathStack.back().parent_path().string()); });
}

void TzdNativeModule::regRuntime(TzdInterpreter *interp)
{
    TzdClassDef *existing = TzdOopManager::getClass("Runtime");
    if (existing)
    {
        interp->setGlobalVariable("Runtime", TzdValue(existing));
        return;
    }

    TzdClassDef *runtimeCls = new TzdClassDef("Runtime");
    ClassMethod captureTrace;
    captureTrace.name = "captureStackTrace";
    captureTrace.isStatic = true;
    captureTrace.isNative = true;
    captureTrace.sourceFile = "native";
    captureTrace.line = 0;

    captureTrace.nativeWrapper = [interp](const std::vector<TzdValue> &args) -> TzdValue
    {
        (void)args;
        std::ostringstream oss;
        oss << "Stack trace:\n";
        for (const auto &frame : interp->m_callStackFrames)
        {
            oss << "  at " << frame << "\n";
        }
        if (interp->m_callStackFrames.empty())
        {
            oss << "  at <entry>\n";
        }
        return TzdValue(oss.str());
    };
    runtimeCls->methods["captureStackTrace"] = captureTrace;

    ClassMethod dynamicCompressM;
    dynamicCompressM.name = "dynamicCompress";
    dynamicCompressM.isStatic = true;
    dynamicCompressM.isNative = true;
    dynamicCompressM.sourceFile = "native";
    dynamicCompressM.nativeWrapper = [interp](const std::vector<TzdValue> &args) -> TzdValue
    {
        (void)args;
        auto s = TzdDynamicCompressor::instance().compressAll(interp);
        std::unordered_map<std::string, TzdValue> res;
        res["totalObjectsScanned"] = TzdValue((double)s.totalObjectsScanned);
        res["scanned"] = TzdValue((double)s.totalObjectsScanned);
        res["instancesCompressed"] = TzdValue((double)s.instancesCompressed);
        res["compressed"] = TzdValue((double)s.instancesCompressed);
        res["stringsDeduped"] = TzdValue((double)s.stringsDeduped);
        res["containersShrunk"] = TzdValue((double)s.containersShrunk);
        res["originalBytes"] = TzdValue((double)s.originalBytes);
        res["compressedBytes"] = TzdValue((double)s.compressedBytes);
        res["bytesSaved"] = TzdValue((double)s.bytesSaved);
        res["saved"] = TzdValue((double)s.bytesSaved);
        res["compressionRatio"] = TzdValue(s.compressionRatio);
        res["ratio"] = TzdValue(s.compressionRatio);
        return TzdValue(res);
    };
    runtimeCls->methods["dynamicCompress"] = dynamicCompressM;

    ClassMethod setDynCompM;
    setDynCompM.name = "setDynamicCompression";
    setDynCompM.isStatic = true;
    setDynCompM.isNative = true;
    setDynCompM.sourceFile = "native";
    setDynCompM.nativeWrapper = [](const std::vector<TzdValue> &args) -> TzdValue
    {
        bool en = !args.empty() ? args[0].bVal : true;
        TzdDynamicCompressor::instance().setEnabled(en);
        return TzdValue(en);
    };
    runtimeCls->methods["setDynamicCompression"] = setDynCompM;

    ClassMethod isDynCompM;
    isDynCompM.name = "isDynamicCompressionEnabled";
    isDynCompM.isStatic = true;
    isDynCompM.isNative = true;
    isDynCompM.sourceFile = "native";
    isDynCompM.nativeWrapper = [](const std::vector<TzdValue> &args) -> TzdValue
    {
        (void)args;
        return TzdValue(TzdDynamicCompressor::instance().isEnabled());
    };
    runtimeCls->methods["isDynamicCompressionEnabled"] = isDynCompM;

    ClassMethod compObjM;
    compObjM.name = "compressObject";
    compObjM.isStatic = true;
    compObjM.isNative = true;
    compObjM.sourceFile = "native";
    compObjM.nativeWrapper = [](const std::vector<TzdValue> &args) -> TzdValue
    {
        if (args.empty() || args[0].type != TzdValue::INSTANCE || !args[0].instanceVal) {
            return TzdValue(0.0);
        }
        size_t saved = TzdDynamicCompressor::instance().compressInstance(args[0].instanceVal);
        return TzdValue((double)saved);
    };
    runtimeCls->methods["compressObject"] = compObjM;

    ClassMethod decompObjM;
    decompObjM.name = "decompressObject";
    decompObjM.isStatic = true;
    decompObjM.isNative = true;
    decompObjM.sourceFile = "native";
    decompObjM.nativeWrapper = [](const std::vector<TzdValue> &args) -> TzdValue
    {
        if (!args.empty() && args[0].type == TzdValue::INSTANCE && args[0].instanceVal) {
            TzdDynamicCompressor::instance().decompressInstance(args[0].instanceVal);
        }
        return TzdValue(true);
    };
    runtimeCls->methods["decompressObject"] = decompObjM;

    ClassMethod setCompListenerM;
    setCompListenerM.name = "setCompressionListener";
    setCompListenerM.isStatic = true;
    setCompListenerM.isNative = true;
    setCompListenerM.sourceFile = "native";
    setCompListenerM.nativeWrapper = [interp](const std::vector<TzdValue> &args) -> TzdValue
    {
        if (args.empty()) return TzdValue(false);
        TzdValue callback = args[0];
        TzdDynamicCompressor::instance().addListener([interp, callback](const TzdCompressionEventInfo& evt) {
            std::unordered_map<std::string, TzdValue> evtMap;
            switch (evt.type) {
                case TzdCompressionEventType::START: evtMap["type"] = TzdValue("start"); break;
                case TzdCompressionEventType::FINISH: evtMap["type"] = TzdValue("finish"); break;
                case TzdCompressionEventType::OBJECT_COMPRESSED: evtMap["type"] = TzdValue("object_compressed"); break;
                case TzdCompressionEventType::OBJECT_DECOMPRESSED: evtMap["type"] = TzdValue("object_decompressed"); break;
            }
            evtMap["className"] = TzdValue(evt.className);
            evtMap["originalBytes"] = TzdValue((double)evt.originalBytes);
            evtMap["compressedBytes"] = TzdValue((double)evt.compressedBytes);
            evtMap["bytesSaved"] = TzdValue((double)evt.bytesSaved);
            evtMap["saved"] = TzdValue((double)evt.bytesSaved);
            evtMap["nonDefaultFields"] = TzdValue((double)evt.nonDefaultFields);
            if (evt.type == TzdCompressionEventType::FINISH) {
                std::unordered_map<std::string, TzdValue> sMap;
                sMap["scanned"] = TzdValue((double)evt.stats.totalObjectsScanned);
                sMap["compressed"] = TzdValue((double)evt.stats.instancesCompressed);
                sMap["saved"] = TzdValue((double)evt.stats.bytesSaved);
                sMap["ratio"] = TzdValue(evt.stats.compressionRatio);
                evtMap["stats"] = TzdValue(sMap);
            }
            try {
                interp->callFunction(callback, { TzdValue(evtMap) });
            } catch (...) {}
        });
        return TzdValue(true);
    };
    runtimeCls->methods["setCompressionListener"] = setCompListenerM;
    runtimeCls->methods["onDynamicCompression"] = setCompListenerM;

    TzdOopManager::registerClass(runtimeCls);
    interp->setGlobalVariable("Runtime", TzdValue(runtimeCls));
}

// --- 2. ??????? ---
void TzdNativeModule::regMath(TzdInterpreter *interp)
{
    auto reg = [&](std::string name, TzdValue::NativeFuncType f)
    {
        TzdValue v(f);
        v.name = name;
        interp->setGlobalVariable(name, v);
    };

    // ??????????????
    reg("abs", [](auto args)
        { return TzdValue(args.empty() ? 0.0 : std::abs(valToDouble(args[0]))); });
    reg("sqrt", [](auto args)
        { return TzdValue(args.empty() ? 0.0 : std::sqrt(valToDouble(args[0]))); });
    reg("sin", [](auto args)
        { return TzdValue(args.empty() ? 0.0 : std::sin(valToDouble(args[0]))); });
    reg("cos", [](auto args)
        { return TzdValue(args.empty() ? 0.0 : std::cos(valToDouble(args[0]))); });
    reg("tan", [](auto args)
        { return TzdValue(args.empty() ? 0.0 : std::tan(valToDouble(args[0]))); });
    reg("asin", [](auto args)
        { return TzdValue(args.empty() ? 0.0 : std::asin(valToDouble(args[0]))); });
    reg("acos", [](auto args)
        { return TzdValue(args.empty() ? 0.0 : std::acos(valToDouble(args[0]))); });
    reg("atan", [](auto args)
        { return TzdValue(args.empty() ? 0.0 : std::atan(valToDouble(args[0]))); });
    reg("log", [](auto args)
        { return TzdValue(args.empty() ? 0.0 : std::log(valToDouble(args[0]))); });
    reg("log10", [](auto args)
        { return TzdValue(args.empty() ? 0.0 : std::log10(valToDouble(args[0]))); });
    reg("exp", [](auto args)
        { return TzdValue(args.empty() ? 0.0 : std::exp(valToDouble(args[0]))); });

    reg("pow", [](auto args)
        { return TzdValue(args.size() < 2 ? 0.0 : std::pow(valToDouble(args[0]), valToDouble(args[1]))); });

    reg("ceil", [](auto args)
        { return TzdValue(args.empty() ? 0.0 : std::ceil(valToDouble(args[0]))); });
    reg("floor", [](auto args)
        { return TzdValue(args.empty() ? 0.0 : std::floor(valToDouble(args[0]))); });
    reg("round", [](auto args)
        { return TzdValue(args.empty() ? 0.0 : std::round(valToDouble(args[0]))); });

    reg("factorial", [](auto args)
        {
        int n = args.empty() ? 0 : (int)valToDouble(args[0]);
        double res = 1.0; for (int i = 2; i <= n; ++i) res *= i;
        return TzdValue(res); });

    // ???????toFraction (?????????????????????????)
    reg("toFraction", [](auto args)
        {
        if (args.empty()) return TzdValue("0/1");
        double val = valToDouble(args[0]);
        double tol = (args.size() > 1) ? valToDouble(args[1]) : 1e-5;
        return TzdValue(doubleToFractionStr(val, tol)); });

    // ??????? AST ??????? Lambda
    auto evalFunc = [interp](const TzdValue &func, double x) -> double
    {
        if (func.type != TzdValue::FUNCTION && func.type != TzdValue::NATIVE_FUNCTION)
            return 0.0;
        std::unordered_map<std::string, TzdValue> callScope;
        if (func.extra && !func.extra->params.empty())
            callScope[func.extra->params[0]] = TzdValue(x);
        interp->scopes.push_back(callScope);
        TzdValue res(0.0);
        try
        {
            std::any v = interp->visit(func.extra ? func.extra->funcBody : nullptr);
            if (v.has_value())
                res = std::any_cast<TzdValue>(v);
        }
        catch (const TzdReturnException &e)
        {
            res = e.value;
        }
        catch (...)
        {
            res = TzdValue(0.0);
        }
        interp->scopes.pop_back();
        return valToDouble(res);
    };

    // ????????
    reg("derivative", [evalFunc](auto args) -> TzdValue
        {
        if (args.size() < 2 || (args[0].type != TzdValue::FUNCTION && args[0].type != TzdValue::NATIVE_FUNCTION)) return TzdValue(0.0);
        TzdValue func = args[0];
        double x = valToDouble(args[1]), h = 1e-4;
        double df = (-evalFunc(func, x + 2 * h) + 8 * evalFunc(func, x + h) - 8 * evalFunc(func, x - h) + evalFunc(func, x - 2 * h)) / (12 * h);
        return TzdValue(df); });

    // ????????????
    reg("solveEq", [evalFunc](auto args) -> TzdValue
        {
        if (args.empty() || (args[0].type != TzdValue::FUNCTION && args[0].type != TzdValue::NATIVE_FUNCTION)) {
            return TzdValue("Error: solveEq requires a function as the 1st argument.");
        }
        TzdValue func = args[0];
        double low = (args.size() > 1) ? valToDouble(args[1]) : -100.0;
        double high = (args.size() > 2) ? valToDouble(args[2]) : 100.0;
        bool asFraction = (args.size() > 3) ? args[3].bVal : false;

        std::vector<double> roots;
        double step = (high - low) / 1000.0;
        if (step <= 0) step = 0.1;

        double x1 = low;
        double y1 = evalFunc(func, x1);

        for (double x2 = low + step; x2 <= high; x2 += step) {
            double y2 = evalFunc(func, x2);
            if (std::isnan(y1) || std::isinf(y1) || std::isnan(y2) || std::isinf(y2)) {
                x1 = x2; y1 = y2; continue;
            }
            if (y1 * y2 <= 0.0) {
                double rl = x1, rh = x2;
                for (int it = 0; it < 40; ++it) {
                    double m = rl + (rh - rl) / 2.0;
                    double ym = evalFunc(func, m);
                    if (std::abs(ym) < 1e-7) { rl = m; break; }
                    if (evalFunc(func, rl) * ym <= 0.0) rh = m;
                    else rl = m;
                }
                if (roots.empty() || std::abs(roots.back() - rl) > 1e-3) {
                    roots.push_back(rl);
                }
            }
            x1 = x2; y1 = y2;
        }

        if (roots.empty()) return TzdValue("No real roots found in range");

        std::vector<TzdValue> resArr;
        for (double r : roots) {
            if (asFraction) resArr.push_back(TzdValue(doubleToFractionStr(r)));
            else resArr.push_back(TzdValue(r));
        }
        return TzdValue(resArr); });

    reg("solveSym", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::STRING) {
            return TzdValue("Error: solveSym requires an equation string as the 1st argument. (e.g., 'x - 1 = 0')");
        }

        std::string eqStr = args[0].sVal;
        // ???????????????????????? "x" ???????
        std::string varStr = (args.size() > 1) ? args[1].sVal : "x";

        try {
            // 1. ????? Fintamath ?????
            fintamath::Expression expr(eqStr);

            // 2. ?????????Fintamath ?? solve ????? 1 ???????????????????????
            fintamath::Expression solutionsExpr = fintamath::solve(expr);

            // 3. ?????????????????
            std::string solutionsStr = solutionsExpr.toString();

            // ?????????????????????????????????? Fintamath ??????????????
            if (solutionsStr.empty()) {
                return TzdValue("No symbolic solutions found.");
            }

            std::vector<TzdValue> resArr;

            // 4. ???? Fintamath ???????????????????? "x = -7 | x = 7"??
            std::stringstream ss(solutionsStr);
            std::string singleSol;
            while (std::getline(ss, singleSol, '|')) {
                size_t first = singleSol.find_first_not_of(" ");
                size_t last = singleSol.find_last_not_of(" ");
                if (first != std::string::npos && last != std::string::npos) {
                    singleSol = singleSol.substr(first, (last - first + 1));
                }
                resArr.push_back(TzdValue(singleSol));
            }
            if (resArr.empty()) {
                return TzdValue("No symbolic solutions found.");
            }

            return TzdValue(resArr);
        }
        catch (const std::exception& e) {
            return TzdValue(std::string("Symbolic Solver Error: ") + e.what());
        }
        catch (...) {
            return TzdValue("Unknown error in Fintamath solver.");
        } });

    reg("simplifySym", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::STRING) {
            return TzdValue("Error: simplifySym requires an expression string. (e.g., '2*x + 3*x')");
        }

        try {
            // Fintamath ?????????????????????
            fintamath::Expression expr(args[0].sVal);
            return TzdValue(expr.toString());
        }
        catch (const std::exception& e) {
            return TzdValue(std::string("Symbolic Simplify Error: ") + e.what());
        } });
    // ?????????????????
    reg("solveIneq", [evalFunc](auto args) -> TzdValue
        {
        if (args.size() < 2 || (args[0].type != TzdValue::FUNCTION && args[0].type != TzdValue::NATIVE_FUNCTION)) {
            return TzdValue("Error: solveIneq(func, opStr, [low, high, asFraction])");
        }
        TzdValue func = args[0];
        std::string op = args[1].sVal;
        double low = (args.size() > 2) ? valToDouble(args[2]) : -100.0;
        double high = (args.size() > 3) ? valToDouble(args[3]) : 100.0;
        bool asFraction = (args.size() > 4) ? args[4].bVal : false;

        auto checkOp = [](double val, const std::string& op) {
            if (op == ">") return val > 1e-7;
            if (op == "<") return val < -1e-7;
            if (op == ">=") return val >= -1e-7;
            if (op == "<=") return val <= 1e-7;
            return false;
            };

        std::vector<double> roots;
        double step = (high - low) / 1000.0;
        if (step <= 0) step = 0.1;
        double x1 = low;
        double y1 = evalFunc(func, x1);
        for (double x2 = low + step; x2 <= high; x2 += step) {
            double y2 = evalFunc(func, x2);
            if (!std::isnan(y1) && !std::isnan(y2) && !std::isinf(y1) && !std::isinf(y2)) {
                if (y1 * y2 <= 0.0) {
                    double rl = x1, rh = x2;
                    for (int it = 0; it < 40; ++it) {
                        double m = rl + (rh - rl) / 2.0;
                        double ym = evalFunc(func, m);
                        if (std::abs(ym) < 1e-7) { rl = m; break; }
                        if (evalFunc(func, rl) * ym <= 0.0) rh = m;
                        else rl = m;
                    }
                    if (roots.empty() || std::abs(roots.back() - rl) > 1e-3) roots.push_back(rl);
                }
            }
            x1 = x2; y1 = y2;
        }

        std::vector<std::pair<double, double>> validIntervals;

        double first_test = roots.empty() ? (low + high) / 2.0 : (low + roots[0]) / 2.0;
        if (checkOp(evalFunc(func, first_test), op)) {
            validIntervals.push_back({ low, roots.empty() ? high : roots[0] });
        }
        for (size_t i = 0; i + 1 < roots.size(); ++i) {
            double mid_test = (roots[i] + roots[i + 1]) / 2.0;
            if (checkOp(evalFunc(func, mid_test), op)) {
                validIntervals.push_back({ roots[i], roots[i + 1] });
            }
        }
        if (!roots.empty()) {
            double last_test = (roots.back() + high) / 2.0;
            if (checkOp(evalFunc(func, last_test), op)) {
                validIntervals.push_back({ roots.back(), high });
            }
        }

        if (validIntervals.empty()) return TzdValue("No solution in range");

        auto formatVal = [asFraction](double v) {
            if (asFraction) return doubleToFractionStr(v);
            std::stringstream ss; ss << std::setprecision(4) << v; return ss.str();
            };

        std::string resultStr = "";
        for (size_t i = 0; i < validIntervals.size(); ++i) {
            if (i > 0) resultStr += " or ";
            double l = validIntervals[i].first;
            double h = validIntervals[i].second;

            if (std::abs(l - low) < 1e-3) {
                resultStr += std::string("x ") + (op.find('=') != std::string::npos ? "<= " : "< ") + formatVal(h);
            }
            else if (std::abs(h - high) < 1e-3) {
                resultStr += std::string("x ") + (op.find('=') != std::string::npos ? ">= " : "> ") + formatVal(l);
            }
            else {
                resultStr += formatVal(l) + (op.find('=') != std::string::npos ? " <= x <= " : " < x < ") + formatVal(h);
            }
        }
        return TzdValue(resultStr); });
}

// --- 4. ????????? ---
void TzdNativeModule::regSystem(TzdInterpreter *interp)
{
    auto reg = [&](std::string name, TzdValue::NativeFuncType f)
    {
        TzdValue v(f);
        v.name = name;
        interp->setGlobalVariable(name, v);
    };

    reg("time", [](auto args)
        { return TzdValue((double)std::time(nullptr)); });
    reg("clock", [](auto args)
        {
        auto now = std::chrono::high_resolution_clock::now();
        static const auto start_time = now;
        std::chrono::duration<double, std::milli> ms_duration = now - start_time;
        return TzdValue(ms_duration.count()); });
    reg("sleep", [](auto args)
        { if (!args.empty()) std::this_thread::sleep_for(std::chrono::milliseconds((int)valToDouble(args[0]))); return TzdValue(); });
    reg("exit", [](auto args)
        { std::exit(args.empty() ? 0 : (int)valToDouble(args[0])); return TzdValue(); });
    reg("getSymbols", [interp](auto args)
        {
        (void)args;

        TzdValue result;
        result.type = TzdValue::MAP;

        TzdValue classesArray;
        classesArray.type = TzdValue::ARRAY;

        TzdValue functionsArray;
        functionsArray.type = TzdValue::ARRAY;

        std::set<std::string> uniqueClasses;
        std::set<std::string> uniqueFunctions;

        // 遍历所有作用域链层级，收集符号
        for (const auto& scope : interp->scopes) {
            for (const auto& [name, val] : scope) {
                if (val.type == TzdValue::CLASS_DEF) {
                    uniqueClasses.insert(name);
                }
                else if (val.type == TzdValue::FUNCTION || val.type == TzdValue::NATIVE_FUNCTION) {
                    uniqueFunctions.insert(name);
                }
            }
        }

        // 装入 TzdValue 格式的 Array 列表
        for (const auto& name : uniqueClasses) {
            classesArray.arrVal.push_back(TzdValue(name));
        }
        for (const auto& name : uniqueFunctions) {
            functionsArray.arrVal.push_back(TzdValue(name));
        }

        // 写入返回的 Map 结构中
        result.mapVal["classes"] = classesArray;
        result.mapVal["functions"] = functionsArray;

        return result; });

    auto getLenFunc = [](auto args)
    {
        if (args.empty())
            return TzdValue(0.0);
        if (args[0].type == TzdValue::ARRAY)
            return TzdValue((double)(args[0].isNativeDoubleArr ? args[0].nativeArr.size() : args[0].arrVal.size()));
        if (args[0].type == TzdValue::STRING || args[0].type == TzdValue::BIGINT ||
            args[0].type == TzdValue::RATIONAL || args[0].type == TzdValue::BIGFLOAT)
            return TzdValue((double)args[0].sVal.length());
        if (args[0].type == TzdValue::MAP)
            return TzdValue((double)args[0].mapVal.size());
        return TzdValue(0.0);
    };
    reg("len", getLenFunc);
    reg("length", getLenFunc);
    reg("size", getLenFunc);
    reg("sys_thread_create", &sys_thread_create);
    reg("sys_thread_start", &sys_thread_start);
    reg("sys_thread_join", &sys_thread_join);
    reg("sys_thread_detach", &sys_thread_detach);

    reg("sys_thread_current_id", [](auto) {
        return TzdValue((double)TzdThreading::TzdThreadManager::instance().getCurrentThreadId());
    });
    reg("sys_thread_get_info", [](auto args) {
        if (args.empty()) return TzdValue();
        auto tcb = resolveTcbFromArg(args[0]);
        if (!tcb) return TzdValue();
        return tcb->toMap();
    });
    reg("sys_thread_list", [](auto) {
        auto ids = TzdThreading::TzdThreadManager::instance().getAllThreadIds();
        std::vector<TzdValue> arr;
        for (auto id : ids) arr.push_back(TzdValue((double)id));
        return TzdValue(arr);
    });
    reg("sys_thread_all_info", [](auto) {
        auto list = TzdThreading::TzdThreadManager::instance().getAllThreadInfos();
        return TzdValue(list);
    });
    reg("sys_thread_sleep", [](auto args) {
        if (!args.empty()) {
            int64_t ms = (int64_t)valToDouble(args[0]);
            if (ms > 0) {
                auto tcb = TzdThreading::TzdThreadManager::instance().getCurrentThread();
                if (tcb) tcb->state = TzdThreading::ThreadState::SLEEPING;
                std::this_thread::sleep_for(std::chrono::milliseconds(ms));
                if (tcb) tcb->state = TzdThreading::ThreadState::RUNNING;
            }
        }
        return TzdValue();
    });
    reg("sys_thread_yield", [](auto) {
        std::this_thread::yield();
        return TzdValue();
    });
    reg("sys_thread_get_result", [](auto args) {
        if (args.empty()) return TzdValue();
        auto tcb = resolveTcbFromArg(args[0]);
        if (!tcb) return TzdValue();
        return tcb->result;
    });
    reg("sys_thread_get_error", [](auto args) {
        if (args.empty()) return TzdValue();
        auto tcb = resolveTcbFromArg(args[0]);
        if (!tcb) return TzdValue();
        std::unordered_map<std::string, TzdValue> m;
        m["has_error"] = TzdValue(tcb->hasError);
        m["message"] = TzdValue(tcb->errorMessage);
        std::vector<TzdValue> stack;
        for (const auto& s : tcb->errorStackTrace) stack.push_back(TzdValue(s));
        m["stack"] = TzdValue(stack);
        return TzdValue(m);
    });
    reg("sys_thread_is_alive", [](auto args) {
        if (args.empty()) return TzdValue(false);
        auto tcb = resolveTcbFromArg(args[0]);
        if (!tcb) return TzdValue(false);
        auto s = tcb->state.load();
        bool alive = (s == TzdThreading::ThreadState::RUNNING || s == TzdThreading::ThreadState::BLOCKED || s == TzdThreading::ThreadState::SLEEPING || s == TzdThreading::ThreadState::PAUSED);
        return TzdValue(alive);
    });

    // --- Thread Stack Tracing & Debugging ---
    reg("sys_thread_get_stack", [](auto args) {
        uint64_t tid = args.empty() ? 0 : (uint64_t)valToDouble(args[0]);
        std::shared_ptr<TzdThreading::ThreadControlBlock> tcb;
        if (tid == 0) {
            tcb = TzdThreading::TzdThreadManager::instance().getCurrentThread();
        } else {
            tcb = resolveTcbFromArg(args[0]);
        }
        if (!tcb) return TzdValue(std::vector<TzdValue>{});
        auto frames = tcb->getStackTrace();
        std::vector<TzdValue> arr;
        for (const auto& f : frames) arr.push_back(TzdValue(f));
        return TzdValue(arr);
    });
    reg("sys_thread_dump_all", [](auto) {
        return TzdValue(TzdThreading::TzdThreadManager::instance().dumpAllStackTraces());
    });
    reg("sys_thread_pause", [](auto args) {
        if (args.empty()) return TzdValue(false);
        auto tcb = resolveTcbFromArg(args[0]);
        if (!tcb) return TzdValue(false);
        tcb->pause();
        TzdThreading::TzdThreadManager::instance().log(tcb->id, tcb->name, "PAUSE", "Thread paused");
        return TzdValue(true);
    });
    reg("sys_thread_resume", [](auto args) {
        if (args.empty()) return TzdValue(false);
        auto tcb = resolveTcbFromArg(args[0]);
        if (!tcb) return TzdValue(false);
        tcb->resume();
        TzdThreading::TzdThreadManager::instance().log(tcb->id, tcb->name, "RESUME", "Thread resumed");
        return TzdValue(true);
    });
    reg("sys_thread_detect_deadlock", [](auto) {
        auto dls = TzdThreading::TzdThreadManager::instance().detectDeadlocks();
        std::vector<TzdValue> arr;
        for (const auto& dl : dls) arr.push_back(TzdValue(dl));
        return TzdValue(arr);
    });

    // --- Thread Logging ---
    reg("sys_thread_log", [](auto args) {
        if (args.empty()) return TzdValue();
        auto tcb = TzdThreading::TzdThreadManager::instance().getCurrentThread();
        uint64_t tid = tcb ? tcb->id : TzdThreading::TzdThreadManager::instance().getCurrentThreadId();
        std::string tname = tcb ? tcb->name : "Thread-" + std::to_string(tid);
        std::string msg = args[0].sVal;
        TzdThreading::TzdThreadManager::instance().log(tid, tname, "USER", msg);
        return TzdValue();
    });
    reg("sys_thread_get_logs", [](auto args) {
        uint64_t filterId = args.empty() ? 0 : (uint64_t)valToDouble(args[0]);
        size_t limit = args.size() > 1 ? (size_t)valToDouble(args[1]) : 100;
        return TzdValue(TzdThreading::TzdThreadManager::instance().getLogs(filterId, limit));
    });
    reg("sys_thread_clear_logs", [](auto) {
        TzdThreading::TzdThreadManager::instance().clearLogs();
        return TzdValue();
    });

    // --- Direct Thread Mailbox Communication ---
    reg("sys_thread_send", [](auto args) {
        if (args.size() < 2) return TzdValue(false);
        auto target = resolveTcbFromArg(args[0]);
        if (!target) return TzdValue(false);
        target->sendMailbox(args[1]);
        auto fromTcb = TzdThreading::TzdThreadManager::instance().getCurrentThread();
        uint64_t fromId = fromTcb ? fromTcb->id : 1;
        TzdThreading::TzdThreadManager::instance().log(fromId, fromTcb ? fromTcb->name : "", "SEND",
            "Message sent to Thread #" + std::to_string(target->id));
        return TzdValue(true);
    });
    reg("sys_thread_receive", [](auto args) {
        int64_t timeoutMs = args.empty() ? -1 : (int64_t)valToDouble(args[0]);
        auto tcb = TzdThreading::TzdThreadManager::instance().getCurrentThread();
        if (!tcb) return TzdValue();
        TzdValue outMsg;
        bool ok = tcb->receiveMailbox(outMsg, timeoutMs);
        if (ok) {
            TzdThreading::TzdThreadManager::instance().log(tcb->id, tcb->name, "RECV", "Message received from mailbox");
            return outMsg;
        }
        return TzdValue();
    });
    reg("sys_thread_try_receive", [](auto) {
        auto tcb = TzdThreading::TzdThreadManager::instance().getCurrentThread();
        if (!tcb) return TzdValue();
        TzdValue outMsg;
        if (tcb->tryReceiveMailbox(outMsg)) {
            return outMsg;
        }
        return TzdValue();
    });
    reg("sys_thread_mailbox_size", [](auto) {
        auto tcb = TzdThreading::TzdThreadManager::instance().getCurrentThread();
        if (!tcb) return TzdValue(0.0);
        return TzdValue((double)tcb->getMailboxSize());
    });

    // --- Channel System ---
    reg("sys_channel_create", [](auto args) {
        size_t cap = args.empty() ? 0 : (size_t)valToDouble(args[0]);
        uint64_t id = TzdThreading::TzdThreadManager::instance().createChannel(cap);
        return TzdValue((double)id);
    });
    reg("sys_channel_send", [](auto args) {
        if (args.size() < 2) return TzdValue(false);
        uint64_t id = (uint64_t)valToDouble(args[0]);
        int64_t timeout = args.size() > 2 ? (int64_t)valToDouble(args[2]) : -1;
        bool ok = TzdThreading::TzdThreadManager::instance().sendChannel(id, args[1], timeout);
        return TzdValue(ok);
    });
    reg("sys_channel_recv", [](auto args) {
        if (args.empty()) return TzdValue();
        uint64_t id = (uint64_t)valToDouble(args[0]);
        int64_t timeout = args.size() > 1 ? (int64_t)valToDouble(args[1]) : -1;
        TzdValue outVal;
        bool ok = TzdThreading::TzdThreadManager::instance().recvChannel(id, outVal, timeout);
        if (ok) return outVal;
        return TzdValue();
    });
    reg("sys_channel_close", [](auto args) {
        if (args.empty()) return TzdValue(false);
        uint64_t id = (uint64_t)valToDouble(args[0]);
        return TzdValue(TzdThreading::TzdThreadManager::instance().closeChannel(id));
    });
    reg("sys_channel_is_closed", [](auto args) {
        if (args.empty()) return TzdValue(true);
        uint64_t id = (uint64_t)valToDouble(args[0]);
        return TzdValue(TzdThreading::TzdThreadManager::instance().isChannelClosed(id));
    });
    reg("sys_channel_size", [](auto args) {
        if (args.empty()) return TzdValue(0.0);
        uint64_t id = (uint64_t)valToDouble(args[0]);
        return TzdValue((double)TzdThreading::TzdThreadManager::instance().getChannelSize(id));
    });
    reg("sys_channel_capacity", [](auto args) {
        if (args.empty()) return TzdValue(0.0);
        uint64_t id = (uint64_t)valToDouble(args[0]);
        return TzdValue((double)TzdThreading::TzdThreadManager::instance().getChannelCapacity(id));
    });
    reg("sys_channel_destroy", [](auto args) {
        if (args.empty()) return TzdValue(false);
        uint64_t id = (uint64_t)valToDouble(args[0]);
        TzdThreading::TzdThreadManager::instance().destroyChannel(id);
        return TzdValue(true);
    });

    // --- Synchronization Primitives: Mutex, CondVar, Event, Atomic ---
    reg("sys_mutex_create", [](auto) {
        return TzdValue((double)TzdThreading::TzdThreadManager::instance().createMutex());
    });
    reg("sys_mutex_lock", [](auto args) {
        if (args.empty()) return TzdValue(false);
        uint64_t id = (uint64_t)valToDouble(args[0]);
        return TzdValue(TzdThreading::TzdThreadManager::instance().lockMutex(id));
    });
    reg("sys_mutex_unlock", [](auto args) {
        if (args.empty()) return TzdValue(false);
        uint64_t id = (uint64_t)valToDouble(args[0]);
        return TzdValue(TzdThreading::TzdThreadManager::instance().unlockMutex(id));
    });
    reg("sys_mutex_try_lock", [](auto args) {
        if (args.empty()) return TzdValue(false);
        uint64_t id = (uint64_t)valToDouble(args[0]);
        int64_t timeout = args.size() > 1 ? (int64_t)valToDouble(args[1]) : 0;
        return TzdValue(TzdThreading::TzdThreadManager::instance().tryLockMutex(id, timeout));
    });
    reg("sys_mutex_destroy", [](auto args) {
        if (args.empty()) return TzdValue(false);
        uint64_t id = (uint64_t)valToDouble(args[0]);
        TzdThreading::TzdThreadManager::instance().destroyMutex(id);
        return TzdValue(true);
    });

    reg("sys_cond_create", [](auto) {
        return TzdValue((double)TzdThreading::TzdThreadManager::instance().createCondVar());
    });
    reg("sys_cond_wait", [](auto args) {
        if (args.size() < 2) return TzdValue(false);
        uint64_t condId = (uint64_t)valToDouble(args[0]);
        uint64_t mutexId = (uint64_t)valToDouble(args[1]);
        int64_t timeout = args.size() > 2 ? (int64_t)valToDouble(args[2]) : -1;
        return TzdValue(TzdThreading::TzdThreadManager::instance().waitCondVar(condId, mutexId, timeout));
    });
    reg("sys_cond_notify", [](auto args) {
        if (args.empty()) return TzdValue(false);
        uint64_t id = (uint64_t)valToDouble(args[0]);
        TzdThreading::TzdThreadManager::instance().notifyCondVar(id);
        return TzdValue(true);
    });
    reg("sys_cond_notify_all", [](auto args) {
        if (args.empty()) return TzdValue(false);
        uint64_t id = (uint64_t)valToDouble(args[0]);
        TzdThreading::TzdThreadManager::instance().notifyAllCondVar(id);
        return TzdValue(true);
    });
    reg("sys_cond_destroy", [](auto args) {
        if (args.empty()) return TzdValue(false);
        uint64_t id = (uint64_t)valToDouble(args[0]);
        TzdThreading::TzdThreadManager::instance().destroyCondVar(id);
        return TzdValue(true);
    });

    reg("sys_event_create", [](auto args) {
        bool manual = args.empty() ? false : TzdInterpreter::isTruthy(args[0]);
        return TzdValue((double)TzdThreading::TzdThreadManager::instance().createEvent(manual));
    });
    reg("sys_event_set", [](auto args) {
        if (args.empty()) return TzdValue(false);
        uint64_t id = (uint64_t)valToDouble(args[0]);
        return TzdValue(TzdThreading::TzdThreadManager::instance().setEvent(id));
    });
    reg("sys_event_reset", [](auto args) {
        if (args.empty()) return TzdValue(false);
        uint64_t id = (uint64_t)valToDouble(args[0]);
        return TzdValue(TzdThreading::TzdThreadManager::instance().resetEvent(id));
    });
    reg("sys_event_wait", [](auto args) {
        if (args.empty()) return TzdValue(false);
        uint64_t id = (uint64_t)valToDouble(args[0]);
        int64_t timeout = args.size() > 1 ? (int64_t)valToDouble(args[1]) : -1;
        return TzdValue(TzdThreading::TzdThreadManager::instance().waitEvent(id, timeout));
    });
    reg("sys_event_is_set", [](auto args) {
        if (args.empty()) return TzdValue(false);
        uint64_t id = (uint64_t)valToDouble(args[0]);
        return TzdValue(TzdThreading::TzdThreadManager::instance().isEventSet(id));
    });
    reg("sys_event_destroy", [](auto args) {
        if (args.empty()) return TzdValue(false);
        uint64_t id = (uint64_t)valToDouble(args[0]);
        TzdThreading::TzdThreadManager::instance().destroyEvent(id);
        return TzdValue(true);
    });

    reg("sys_atomic_create", [](auto args) {
        int64_t initial = args.empty() ? 0 : (int64_t)valToDouble(args[0]);
        return TzdValue((double)TzdThreading::TzdThreadManager::instance().createAtomic(initial));
    });
    reg("sys_atomic_get", [](auto args) {
        if (args.empty()) return TzdValue(0.0);
        uint64_t id = (uint64_t)valToDouble(args[0]);
        return TzdValue((double)TzdThreading::TzdThreadManager::instance().getAtomic(id));
    });
    reg("sys_atomic_set", [](auto args) {
        if (args.size() < 2) return TzdValue();
        uint64_t id = (uint64_t)valToDouble(args[0]);
        int64_t val = (int64_t)valToDouble(args[1]);
        TzdThreading::TzdThreadManager::instance().setAtomic(id, val);
        return TzdValue();
    });
    reg("sys_atomic_add", [](auto args) {
        if (args.size() < 2) return TzdValue(0.0);
        uint64_t id = (uint64_t)valToDouble(args[0]);
        int64_t delta = (int64_t)valToDouble(args[1]);
        return TzdValue((double)TzdThreading::TzdThreadManager::instance().addAtomic(id, delta));
    });
    reg("sys_atomic_cas", [](auto args) {
        if (args.size() < 3) return TzdValue(false);
        uint64_t id = (uint64_t)valToDouble(args[0]);
        int64_t expected = (int64_t)valToDouble(args[1]);
        int64_t desired = (int64_t)valToDouble(args[2]);
        return TzdValue(TzdThreading::TzdThreadManager::instance().casAtomic(id, expected, desired));
    });
    reg("sys_atomic_destroy", [](auto args) {
        if (args.empty()) return TzdValue(false);
        uint64_t id = (uint64_t)valToDouble(args[0]);
        TzdThreading::TzdThreadManager::instance().destroyAtomic(id);
        return TzdValue(true);
    });
    reg("type", [](auto args)
        {
        if (args.empty()) return TzdValue("NONE");
        switch (args[0].type) {
        case TzdValue::FLOAT: case TzdValue::DOUBLE: return TzdValue("FLOAT");
        case TzdValue::STRING: return TzdValue("STRING");
        case TzdValue::BOOL: return TzdValue("BOOL");
        case TzdValue::FUNCTION: return TzdValue("FUNCTION");
        case TzdValue::NATIVE_FUNCTION: return TzdValue("FUNCTION");
        case TzdValue::ARRAY: return TzdValue("ARRAY");
        case TzdValue::MAP: return TzdValue("MAP");
        case TzdValue::INSTANCE: return TzdValue("INSTANCE");
        case TzdValue::CLASS_DEF: return TzdValue("CLASS");
        case TzdValue::POINTER: return TzdValue("POINTER");
        case TzdValue::TENSOR: return TzdValue("TENSOR");
        case TzdValue::NONE: return TzdValue("NONE");
        default: return TzdValue("INT");
        } });

    reg("parseInt", [](auto args)
        {
        if (args.size() < 2) return TzdValue(0.0);
        try { return TzdValue((double)std::stoll(args[0].sVal, nullptr, (int)valToDouble(args[1]))); }
        catch (...) { return TzdValue(0.0); } });

    reg("toString", [interp](auto args)
        {
        if (args.empty()) return TzdValue("");
        if (args.size() < 2) return TzdValue(interp->getAsString(args[0]));

        long long val = std::abs((long long)valToDouble(args[0]));
        int base = (int)valToDouble(args[1]);
        if (base < 2 || base > 36) return TzdValue("Error: Base out of range (2-36)");

        const char* digits = "0123456789abcdefghijklmnopqrstuvwxyz";
        std::string s;
        do {
            s = digits[val % base] + s;
            val /= base;
        } while (val > 0);

        return TzdValue((valToDouble(args[0]) < 0 ? "-" : "") + s); });

    reg("getClassInfo", [interp](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue::Error("getClassInfo ?????????? (??????????????)");
        TzdClassDef* targetClass = nullptr;
        TzdValue& input = args[0];

        if (input.type == TzdValue::INSTANCE && input.instanceVal) targetClass = input.instanceVal->definition;
        else if (input.type == TzdValue::CLASS_DEF) targetClass = input.classDefVal;
        else if (input.type == TzdValue::STRING) targetClass = TzdOopManager::getClass(input.sVal);

        if (!targetClass) return TzdValue::Error("????????????????");

        std::unordered_map<std::string, TzdValue> info;
        info["name"] = TzdValue(targetClass->fullName);
        info["parent"] = TzdValue(targetClass->parentName.empty() ? "None" : targetClass->parentName);

        std::vector<TzdValue> fieldsList;
        for (auto const& [name, field] : targetClass->fields) {
            std::unordered_map<std::string, TzdValue> fMap;
            fMap["name"] = TzdValue(name);
            fMap["type"] = TzdValue(field.type);
            fMap["isStatic"] = TzdValue((bool)field.isStatic);
            fieldsList.push_back(TzdValue(fMap));
        }
        info["fields"] = TzdValue(fieldsList);

        std::vector<TzdValue> methodsList;
        for (auto const& [name, method] : targetClass->methods) {
            methodsList.push_back(TzdValue(name + "()"));
        }
        info["methods"] = TzdValue(methodsList);

        return TzdValue(info); });

    reg("bit", [](auto args)
        {
        if (args.size() < 2) return TzdValue(0.0);
        long long a = (long long)valToDouble(args[0]); std::string op = args[1].sVal;
        if (op == "NOT") return TzdValue((double)~a);
        if (args.size() < 3) return TzdValue(0.0);
        long long b = (long long)valToDouble(args[2]);
        if (op == "AND") return TzdValue((double)(a & b));
        if (op == "OR")  return TzdValue((double)(a | b));
        if (op == "XOR") return TzdValue((double)(a ^ b));
        if (op == "LSH") return TzdValue((double)(a << b));
        if (op == "RSH") return TzdValue((double)(a >> b));
        return TzdValue(0.0); });

    reg("hexDump", [](auto args)
        {
        if (args.empty()) return TzdValue("");
        std::stringstream ss; ss << std::hex << std::setfill('0');
        for (unsigned char c : args[0].sVal) ss << std::setw(2) << (int)c << " ";
        return TzdValue(ss.str()); });

    reg("getFunctions", [interp](auto args)
        {
        std::vector<TzdValue> names; std::set<std::string> seen;
        for (auto it = interp->scopes.rbegin(); it != interp->scopes.rend(); ++it) {
            for (auto const& [name, val] : *it) {
                if ((val.type == TzdValue::FUNCTION || val.type == TzdValue::NATIVE_FUNCTION) && seen.find(name) == seen.end()) {
                    names.push_back(TzdValue(name)); seen.insert(name);
                }
            }
        }
        return TzdValue(names); });

    reg("getNativeFunctions", [](auto args) -> TzdValue
        {
        // 获取所有内置原生函数元数据
        struct NativeMeta { std::string name; std::string params; std::string desc; };
        static const std::vector<NativeMeta> nativeRegistry = {
            // 模块与环境相关
            { "addIncludePath", "path", "添加自定义脚本头文件(Include)搜索路径" },
            { "getScriptPath", "", "获取当前正在执行的脚本文件绝对路径" },
            { "getScriptDir", "", "获取当前正在执行脚本所在的目录" },
            // 矩阵与线性代数 (Eigen)
            { "identity", "[size=1]", "生成指定维度的单位方阵" },
            { "zeros", "rows, [cols]", "生成全零矩阵或行向量" },
            { "ones", "rows, [cols]", "生成全幺矩阵或行向量" },
            { "matrixMul", "matA, matB", "计算两个矩阵的乘积" },
            { "transpose", "matrix", "计算输入矩阵的转置矩阵" },
            { "inverse", "matrix", "计算方阵的逆矩阵（要求行列式非零）" },
            { "det", "matrix", "计算方阵的行列式 (Determinant)" },
            { "trace", "matrix", "计算方阵的主对角线迹 (Trace)" },
            { "rank", "matrix", "使用完全主元LU分解计算矩阵的秩" },
            { "solve", "matA, matB", "求解线性方程组 A * X = B" },
            { "norm", "matrix", "计算矩阵或向量的 Frobenius 范数" },
            { "dot", "vecA, vecB", "计算两个同维度向量的点积" },
            { "reshape", "matrix, rows, cols", "在保持元素总数不变的前提下重新调整矩阵维度" },
            // 基础数学与高精度
            { "abs", "val", "计算绝对值" }, { "sqrt", "val", "计算非负数算术平方根" },
            { "sin", "rad", "正弦函数(弧度制)" }, { "cos", "rad", "余弦函数(弧度制)" }, { "tan", "rad", "正切函数(弧度制)" },
            { "asin", "val", "反正弦主值函数" }, { "acos", "val", "反余弦主值函数" }, { "atan", "val", "反正切主值函数" },
            { "log", "val", "以 e 为底的自然对数" }, { "log10", "val", "以 10 为底的常用对数" }, { "exp", "val", "指数函数 e^x" },
            { "pow", "base, exp", "幂函数计算 base^exp" },
            { "ceil", "val", "向上取整" }, { "floor", "val", "向下取整" }, { "round", "val", "四舍五入到最近整数" },
            { "factorial", "n", "阶乘 (n!)" },
            { "bigintFactorial", "n", "大数阶乘（任意精度 n!）" },
            { "powmod", "base, exp, mod", "模幂运算 base^exp mod m" },
            { "isBigint", "x", "检查 x 是否为 BIGINT 类型" },
            { "bigintGcd", "a, b", "大整数最大公约数" },
            { "setBigIntMaxDigits", "n", "设置 BIGINT 最大位数（防止内存耗尽）" },
            { "getBigIntMaxDigits", "", "获取 BIGINT 最大位数限制" },
            { "bigint", "x", "将数值转换为 BIGINT 类型" },
            { "rational", "num, den", "创建分数 num/den" },
            { "toFraction", "val, [tolerance=1e-5]", "将浮点数转为精确分数" },
            { "derivative", "func, x", "使用中心差分数值方法计算指定函数在 x 处的数值导数" },
            { "solveEq", "func, [low=-100], [high=100], [asFraction=false]", "使用二分法在区间内求解单变量非线性方程 func(x) = 0 的根" },
            { "solveSym", "eqStr, [var='x']", "调用 Fintamath 符号求解引擎解析方程的解析解" },
            { "simplifySym", "exprStr", "调用 Fintamath 符号代数系统化简数学表达式" },
            { "solveIneq", "func, opStr, [low=-100], [high=100], [asFraction=false]", "在指定区间上根据比较符号 opStr 求解单变量不等式区间解" },
            // 系统与通用工具函数
            { "time", "", "获取自Unix纪元至今的高精度秒级时间戳" },
            { "clock", "", "获取程序进程启动至今所消耗的 CPU 执行时间" },
            { "sleep", "ms", "使当前执行线程挂起/休眠指定的毫秒数" },
            { "exit", "[code=0]", "退出脚本引擎并返回状态码" },
            { "len", "container", "获取字符串、数组或映射容器的长度" },
            { "type", "val", "获取给定值的底层数据类型字符串" },
            { "parseInt", "str, base", "根据指定基数(2-36)将字符串解析为整型数值" },
            { "toString", "val, [base]", "将变量转换为字符串表示形式(支持2-36进制整数格式化)" },
            { "getClassInfo", "target", "反射并提取实例对象或类原型的全部元数据 OOP 结构信息" },
            { "bit", "a, opStr, [b]", "执行位运算支持的操作符包括 NOT, AND, OR, XOR, LSH, RSH" },
            { "hexDump", "str", "将二进制数据或字符串格式化为可读的十六进制 Hex Dump 视图" },
            { "getFunctions", "", "获取当前解释器作用域内已定义的所有用户级自定义函数列表" },
            { "getNativeFunctions", "", "获取当前引擎已注册并暴露的所有 C++ 原生底层函数元数据" },
            // IO与图形展示
            { "input", "[prompt]", "向控制台打印提示文字并读取一行标准输入 ANSI 文本数据" },
            { "readFile", "path", "以 UTF-8 编码完整读取指定路径的文件内容" },
            { "writeFile", "path, content", "向指定文件覆写写入纯文本或二进制数据" },
            { "plot", "funcs..., start, end, [step]", "将多个数学函数曲线通过 WebGL 进行交互式绘制展示" }
        };

        std::vector<TzdValue> resultList;
        for (const auto& item : nativeRegistry) {
            std::unordered_map<std::string, TzdValue> node;
            node["name"] = TzdValue(item.name);
            node["params"] = TzdValue(item.params);
            node["description"] = TzdValue(item.desc);
            resultList.push_back(TzdValue(node));
        }
        return TzdValue(resultList); });

    reg("getArraysInfo", [interp](auto args) -> TzdValue
        {
        std::unordered_map<std::string, TzdValue> arraysMap;
        std::set<std::string> seen;
        for (auto it = interp->scopes.rbegin(); it != interp->scopes.rend(); ++it) {
            for (auto const& [name, val] : *it) {
                if (val.type == TzdValue::ARRAY && seen.find(name) == seen.end()) {
                    seen.insert(name);
                    std::unordered_map<std::string, TzdValue> arrayMeta;
                    arrayMeta["length"] = TzdValue((double)(val.isNativeDoubleArr ? val.nativeArr.size() : val.arrVal.size()));
                    arrayMeta["data"] = val;
                    arraysMap[name] = TzdValue(arrayMeta);
                }
            }
        }
        return TzdValue(arraysMap); });

    reg("memSize", [](auto args) -> TzdValue
        {
        if (args.empty()) {
            return TzdValue(0);
        }
        std::function<int(const TzdValue&)> auditSize = [&](const TzdValue& val) -> int {
            switch (val.type) {
            case TzdValue::STRING:
            case TzdValue::BIGINT:
            case TzdValue::RATIONAL:
            case TzdValue::BIGFLOAT:
                return (int)(sizeof(std::string) + val.sVal.capacity());

            case TzdValue::ARRAY: {
                if (val.isNativeDoubleArr) {
                    return (int)(sizeof(std::vector<double>) + (val.nativeArr.capacity() * sizeof(double)));
                }
                int size = (int)(sizeof(std::vector<TzdValue>) + (val.arrVal.capacity() * sizeof(TzdValue)));
                for (const auto& item : val.arrVal) {
                    size += auditSize(item);
                }
                return size;
            }

            case TzdValue::MAP: {
                int size = (int)sizeof(std::unordered_map<std::string, TzdValue>);
                for (const auto& [k, v] : val.mapVal) {
                    size += (int)(k.capacity() + sizeof(TzdValue) + auditSize(v));
                }
                return size;
            }

            case TzdValue::INSTANCE: {
                if (!val.instanceVal || !val.instanceVal->definition) return 0;
                int size = (int)(sizeof(void*) + sizeof(TzdInstance));
                size += (int)(val.instanceVal->fieldValues.capacity() * sizeof(TzdValue));
                for (const auto& pair : val.instanceVal->definition->fieldIndices) {
                    if (pair.second >= 0 && pair.second < (int)val.instanceVal->fieldValues.size()) {
                        const TzdValue& fieldValue = val.instanceVal->fieldValues[pair.second];
                        size += (int)(pair.first.capacity() + auditSize(fieldValue));
                    }
                }
                return size;
            }

            case TzdValue::INT: [[fallthrough]];
            case TzdValue::UINT: [[fallthrough]];
            case TzdValue::FLOAT:  return 4;

            case TzdValue::LONG: [[fallthrough]];
            case TzdValue::ULONG: [[fallthrough]];
            case TzdValue::DOUBLE: return 8;

            case TzdValue::SHORT: [[fallthrough]];
            case TzdValue::USHORT: return 2;

            case TzdValue::SBYTE: [[fallthrough]];
            case TzdValue::BYTE: [[fallthrough]];
            case TzdValue::BOOL:   return 1;

            case TzdValue::POINTER: return 8;
            case TzdValue::NONE:    return 0;

            default:                return 8;
            }
            };

        const auto& target = args[0];

        if (target.type == TzdValue::STRING || target.type == TzdValue::BIGINT ||
            target.type == TzdValue::RATIONAL || target.type == TzdValue::BIGFLOAT) {
            return TzdValue((int)target.sVal.length());
        }
        if (target.type == TzdValue::ARRAY) {
            return TzdValue((int)(target.isNativeDoubleArr ? target.nativeArr.size() : target.arrVal.size()));
        }
        if (target.type == TzdValue::MAP) {
            return TzdValue((int)target.mapVal.size());
        }
        
        return TzdValue(auditSize(target)); });
}

// --- 5. ????? IO ---
void TzdNativeModule::regIO(TzdInterpreter *interp)
{
    auto reg = [&](std::string name, TzdValue::NativeFuncType f)
    {
        TzdValue v(f);
        v.name = name;
        interp->setGlobalVariable(name, v);
    };

    extern bool IsUTF8(const std::string &str);
    reg("input", [interp](auto args)
        {
        if (!args.empty()) {
            std::cout << interp->getAsString(args[0]);
            std::cout.flush();
        }
        if (std::cin.fail() && !std::cin.bad()) {
            std::cin.clear();
        }
#ifdef _WIN32
        HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
        DWORD prevConsoleMode = 0;
        bool isConsole = GetConsoleMode(hIn, &prevConsoleMode);
        if (isConsole) {
            SetConsoleMode(hIn, prevConsoleMode | ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT | ENABLE_PROCESSED_INPUT);
        }
#endif
        std::string in;
        if (std::getline(std::cin, in)) {
#ifdef _WIN32
            if (isConsole) {
                SetConsoleMode(hIn, prevConsoleMode);
            }
#endif
            if (!in.empty() && in.back() == '\r') {
                in.pop_back();
            }
            if (in.size() >= 3 && (unsigned char)in[0] == 0xEF && (unsigned char)in[1] == 0xBB && (unsigned char)in[2] == 0xBF) {
                in.erase(0, 3);
            }
            return TzdValue(IsUTF8(in) ? in : AnsiToUtf8(in));
        }
#ifdef _WIN32
        if (isConsole) {
            SetConsoleMode(hIn, prevConsoleMode);
        }
#endif
        return TzdValue("");
        });

    reg("readFile", [](auto args)
        {
        std::ifstream f(args[0].sVal); if (!f) return TzdValue("Error: File not found");
        std::stringstream ss; ss << f.rdbuf(); return TzdValue(ss.str()); });

    reg("writeFile", [](auto args)
        {
        if (args.size() < 2) return TzdValue(false);
        std::ofstream f(args[0].sVal); if (!f) return TzdValue(false);
        f << args[1].sVal; return TzdValue(true); });
}

// --- 6. ?????? (???????????) ---
void TzdNativeModule::regPlot(TzdInterpreter *interp)
{
    auto reg = [&](std::string name, TzdValue::NativeFuncType f)
    {
        TzdValue v(f);
        v.name = name;
        interp->setGlobalVariable(name, v);
    };

    reg("plot", [interp](std::vector<TzdValue> args) -> TzdValue
        {
        if (args.empty()) return TzdValue("Error: plot(func, start, end, [step])");
        size_t argIdx = 0;
        std::vector<TzdValue> functions;
        std::vector<std::string> targetNames;

        while (argIdx < args.size() && (args[argIdx].type == TzdValue::FUNCTION || args[argIdx].type == TzdValue::NATIVE_FUNCTION)) {
            if (!args[argIdx].name.empty()) targetNames.push_back(args[argIdx].name);
            functions.push_back(args[argIdx++]);
        }

        double start = (argIdx < args.size()) ? valToDouble(args[argIdx++]) : -3.14;
        double end = (argIdx < args.size()) ? valToDouble(args[argIdx++]) : 3.14;
        double step = (argIdx < args.size()) ? valToDouble(args[argIdx++]) : 0.05;

        if (std::abs(start - end) < 1e-9) {
            std::fprintf(stderr, TzdMth::PLOT_RANGE_EQUAL, start, end); std::cerr << std::endl;
            return TzdValue(false);
        }
        if (start > end) { std::cout << TzdMth::PLOT_SWAP_WARN << std::endl; std::swap(start, end); }

        interp->m_lastPlot.active = true;
        interp->m_lastPlot.targetFuncNames = targetNames;
        interp->m_lastPlot.start = start;
        interp->m_lastPlot.end = end;
        interp->m_lastPlot.step = step;

        interp->internalRenderPlot(functions, start, end, step);
        return TzdValue(true); });

    interp->onFunctionRedefined([interp](const std::string &name, const TzdValue &newVal, antlr4::ParserRuleContext *ctx)
                                {
        if (interp->m_lastPlot.active) {
            auto& state = interp->m_lastPlot;
            if (std::find(state.targetFuncNames.begin(), state.targetFuncNames.end(), name) != state.targetFuncNames.end()) {
                std::vector<TzdValue> currentFuncs;
                try {
                    for (const auto& fName : state.targetFuncNames) currentFuncs.push_back(interp->getVariable(fName, ctx));
                    if (!currentFuncs.empty()) interp->internalRenderPlot(currentFuncs, state.start, state.end, state.step);
                }
                catch (...) {}
            }
        } });
}

// ======================== String functions ========================
void TzdNativeModule::regString(TzdInterpreter *interp)
{
    auto reg = [&](std::string name, TzdValue::NativeFuncType f)
    {
        TzdValue v(f);
        v.name = name;
        interp->setGlobalVariable(name, v);
    };

    reg("split", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue();
        std::string s = args[0].sVal, delim = args[1].sVal;
        std::vector<TzdValue> result;
        if (delim.empty()) { result.push_back(TzdValue(s)); return TzdValue(result); }
        size_t start = 0, end;
        while ((end = s.find(delim, start)) != std::string::npos) {
            result.push_back(TzdValue(s.substr(start, end - start)));
            start = end + delim.length();
        }
        result.push_back(TzdValue(s.substr(start)));
        return TzdValue(result); });

    reg("join", [](auto args) -> TzdValue
        {
        if (args.size() < 2 || args[0].type != TzdValue::ARRAY) return TzdValue("");
        std::string delim = args[1].sVal;
        std::string result;
        for (size_t i = 0; i < args[0].arrVal.size(); ++i) {
            if (i > 0) result += delim;
            if (args[0].arrVal[i].type == TzdValue::STRING) result += args[0].arrVal[i].sVal;
            else result += std::to_string(valToDouble(args[0].arrVal[i]));
        }
        return TzdValue(result); });

    reg("replace", [](auto args) -> TzdValue
        {
        if (args.size() < 3) return TzdValue();
        std::string s = args[0].sVal, from = args[1].sVal, to = args[2].sVal;
        if (from.empty()) return TzdValue(s);
        size_t pos = 0;
        while ((pos = s.find(from, pos)) != std::string::npos) {
            s.replace(pos, from.length(), to);
            pos += to.length();
        }
        return TzdValue(s); });

    reg("substring", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue("");
        std::string s = args[0].sVal;
        int start = (int)valToDouble(args[1]);
        if (start < 0) start = (int)s.length() + start;
        if (start < 0) start = 0;
        if (start >= (int)s.length()) return TzdValue("");
        int end = (args.size() > 2) ? (int)valToDouble(args[2]) : (int)s.length();
        if (end < 0) end = (int)s.length() + end;
        if (end < start) return TzdValue("");
        if (end > (int)s.length()) end = (int)s.length();
        return TzdValue(s.substr(start, end - start)); });

    reg("trim", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("");
        std::string s = args[0].sVal;
        size_t first = s.find_first_not_of(" \t\r\n\v\f");
        if (first == std::string::npos) return TzdValue("");
        size_t last = s.find_last_not_of(" \t\r\n\v\f");
        return TzdValue(s.substr(first, last - first + 1)); });

    reg("toUpper", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("");
        std::string s = args[0].sVal;
        std::transform(s.begin(), s.end(), s.begin(), ::toupper);
        return TzdValue(s); });

    reg("toLower", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("");
        std::string s = args[0].sVal;
        std::transform(s.begin(), s.end(), s.begin(), ::tolower);
        return TzdValue(s); });

    reg("contains", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue(false);
        return TzdValue(args[0].sVal.find(args[1].sVal) != std::string::npos); });

    reg("startsWith", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue(false);
        return TzdValue(args[0].sVal.rfind(args[1].sVal, 0) == 0); });

    reg("endsWith", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue(false);
        const std::string& s = args[0].sVal;
        const std::string& suffix = args[1].sVal;
        if (suffix.length() > s.length()) return TzdValue(false);
        return TzdValue(s.compare(s.length() - suffix.length(), suffix.length(), suffix) == 0); });

    reg("indexOf", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue(-1.0);
        size_t pos = args[0].sVal.find(args[1].sVal);
        if (pos == std::string::npos) return TzdValue(-1.0);
        return TzdValue((double)pos); });

    reg("lastIndexOf", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue(-1.0);
        size_t pos = args[0].sVal.rfind(args[1].sVal);
        if (pos == std::string::npos) return TzdValue(-1.0);
        return TzdValue((double)pos); });

    reg("charAt", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue("");
        int idx = (int)valToDouble(args[1]);
        if (idx < 0 || idx >= (int)args[0].sVal.length()) return TzdValue("");
        return TzdValue(std::string(1, args[0].sVal[idx])); });

    reg("reverseStr", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("");
        std::string s = args[0].sVal;
        std::reverse(s.begin(), s.end());
        return TzdValue(s); });

    reg("splitRegex", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue();
        try {
            std::regex re(args[1].sVal);
            std::sregex_token_iterator it(args[0].sVal.begin(), args[0].sVal.end(), re, -1);
            std::sregex_token_iterator end;
            std::vector<TzdValue> result;
            for (; it != end; ++it) result.push_back(TzdValue(it->str()));
            return TzdValue(result);
        } catch (...) { return TzdValue(); } });

    reg("replaceRegex", [](auto args) -> TzdValue
        {
        if (args.size() < 3) return TzdValue();
        try {
            std::regex re(args[1].sVal);
            return TzdValue(std::regex_replace(args[0].sVal, re, args[2].sVal));
        } catch (...) { return TzdValue(args[0].sVal); } });

    reg("match", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue(false);
        try {
            return TzdValue(std::regex_search(args[0].sVal, std::regex(args[1].sVal)));
        } catch (...) { return TzdValue(false); } });

    reg("repeat", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue("");
        int n = (int)valToDouble(args[1]);
        if (n <= 0) return TzdValue("");
        std::string result;
        for (int i = 0; i < n; ++i) result += args[0].sVal;
        return TzdValue(result); });

    reg("padLeft", [](auto args) -> TzdValue
        {
        if (args.size() < 3) return TzdValue();
        std::string s = args[0].sVal;
        int width = (int)valToDouble(args[1]);
        char pad = args[2].sVal.empty() ? ' ' : args[2].sVal[0];
        if ((int)s.length() >= width) return TzdValue(s);
        return TzdValue(std::string(width - s.length(), pad) + s); });

    reg("padRight", [](auto args) -> TzdValue
        {
        if (args.size() < 3) return TzdValue();
        std::string s = args[0].sVal;
        int width = (int)valToDouble(args[1]);
        char pad = args[2].sVal.empty() ? ' ' : args[2].sVal[0];
        if ((int)s.length() >= width) return TzdValue(s);
        return TzdValue(s + std::string(width - s.length(), pad)); });

    reg("format", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("");
        std::string fmt = args[0].sVal;
        std::string result;
        size_t argIdx = 1;
        for (size_t i = 0; i < fmt.length(); ++i) {
            if (fmt[i] == '{' && i + 1 < fmt.length() && fmt[i+1] == '}') {
                if (argIdx < args.size()) {
                    if (args[argIdx].type == TzdValue::STRING) result += args[argIdx].sVal;
                    else result += std::to_string(valToDouble(args[argIdx]));
                    ++argIdx;
                }
                ++i;
            } else {
                result += fmt[i];
            }
        }
        return TzdValue(result); });
}

// ======================== Array functions ========================
void TzdNativeModule::regArray(TzdInterpreter *interp)
{
    auto reg = [&](std::string name, TzdValue::NativeFuncType f)
    {
        TzdValue v(f);
        v.name = name;
        interp->setGlobalVariable(name, v);
    };

    auto pushFn = [](auto args) -> TzdValue
    {
        if (args.empty() || args[0].type != TzdValue::ARRAY)
            return TzdValue();
        TzdValue result = args[0];
        if (result.isNativeDoubleArr)
        {
            bool allDouble = true;
            for (size_t i = 1; i < args.size(); ++i)
            {
                if (args[i].type != TzdValue::DOUBLE && args[i].type != TzdValue::INT &&
                    args[i].type != TzdValue::FLOAT && args[i].type != TzdValue::LONG)
                {
                    allDouble = false;
                    break;
                }
            }
            if (allDouble)
            {
                for (size_t i = 1; i < args.size(); ++i)
                    result.nativeArr.push_back(valToDouble(args[i]));
                result.syncFastBuf();
                return result;
            }
            else
            {
                result.arrVal.reserve(result.nativeArr.size() + args.size() - 1);
                for (double d : result.nativeArr)
                    result.arrVal.push_back(TzdValue(d));
                result.nativeArr.clear();
                result.isNativeDoubleArr = false;
                result.syncFastBuf();
            }
        }
        for (size_t i = 1; i < args.size(); ++i)
            result.arrVal.push_back(args[i]);
        result.syncFastBuf();
        return result;
    };
    reg("push", pushFn);
    reg("array_push", pushFn);

    auto popFn = [](auto args) -> TzdValue
    {
        if (args.empty() || args[0].type != TzdValue::ARRAY)
            return TzdValue();
        if (args[0].isNativeDoubleArr)
        {
            if (args[0].nativeArr.empty()) return TzdValue();
            return TzdValue(args[0].nativeArr.back());
        }
        if (args[0].arrVal.empty())
            return TzdValue();
        return args[0].arrVal.back();
    };
    reg("pop", popFn);
    reg("array_pop", popFn);

    reg("shift", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::ARRAY || args[0].arrVal.empty()) return TzdValue();
        return args[0].arrVal.front(); });

    reg("unshift", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::ARRAY) return TzdValue();
        TzdValue result;
        result.type = TzdValue::ARRAY;
        for (size_t i = 1; i < args.size(); ++i) result.arrVal.push_back(args[i]);
        for (const auto& item : args[0].arrVal) result.arrVal.push_back(item);
        return result; });

    reg("slice", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::ARRAY) return TzdValue();
        const auto& arr = args[0].arrVal;
        int sz = (int)arr.size();
        int start = (args.size() > 1) ? (int)valToDouble(args[1]) : 0;
        int end = (args.size() > 2) ? (int)valToDouble(args[2]) : sz;
        if (start < 0) start = sz + start; if (start < 0) start = 0;
        if (end < 0) end = sz + end; if (end < 0) end = 0;
        if (start > sz) start = sz; if (end > sz) end = sz;
        if (end < start) end = start;
        std::vector<TzdValue> result(arr.begin() + start, arr.begin() + end);
        return TzdValue(result); });

    reg("concat", [](auto args) -> TzdValue
        {
        TzdValue result;
        result.type = TzdValue::ARRAY;
        for (const auto& arg : args) {
            if (arg.type == TzdValue::ARRAY) {
                for (const auto& item : arg.arrVal) result.arrVal.push_back(item);
            } else {
                result.arrVal.push_back(arg);
            }
        }
        return result; });

    reg("reverse", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::ARRAY) return TzdValue();
        TzdValue result = args[0];
        std::reverse(result.arrVal.begin(), result.arrVal.end());
        return result; });

    reg("sort", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::ARRAY) return TzdValue();
        TzdValue result = args[0];
        std::sort(result.arrVal.begin(), result.arrVal.end(), [](const TzdValue& a, const TzdValue& b) {
            return valToDouble(a) < valToDouble(b);
        });
        return result; });

    reg("range", [](auto args) -> TzdValue
        {
        double start = (args.size() > 0) ? valToDouble(args[0]) : 0;
        double end = (args.size() > 1) ? valToDouble(args[1]) : start;
        double step = (args.size() > 2) ? valToDouble(args[2]) : 1.0;
        if (step == 0) step = 1.0;
        TzdValue result;
        result.type = TzdValue::ARRAY;
        result.isNativeDoubleArr = true;
        int count = 0;
        if (step > 0 && end > start) {
            count = (int)std::ceil((end - start) / step);
        } else if (step < 0 && start > end) {
            count = (int)std::ceil((start - end) / (-step));
        }
        if (count > 0) {
            result.nativeArr.resize((size_t)count);
            double* data = result.nativeArr.data();

            if (step == 1.0) {
#if defined(_M_X64) || defined(__x86_64__)
                int i = 0;
                while (i < count && (reinterpret_cast<uintptr_t>(data + i) & 31) != 0) {
                    data[i] = start + (double)i;
                    i++;
                }

                __m256d vOffsets0 = _mm256_set_pd(3.0, 2.0, 1.0, 0.0);
                __m256d vOffsets1 = _mm256_set_pd(7.0, 6.0, 5.0, 4.0);
                __m256d vOffsets2 = _mm256_set_pd(11.0, 10.0, 9.0, 8.0);
                __m256d vOffsets3 = _mm256_set_pd(15.0, 14.0, 13.0, 12.0);
                __m256d vStep16 = _mm256_set1_pd(16.0);
                __m256d vBase = _mm256_set1_pd(start + (double)i);
                __m256d vVal0 = _mm256_add_pd(vBase, vOffsets0);
                __m256d vVal1 = _mm256_add_pd(vBase, vOffsets1);
                __m256d vVal2 = _mm256_add_pd(vBase, vOffsets2);
                __m256d vVal3 = _mm256_add_pd(vBase, vOffsets3);
                int limit16 = count - 15;

                if (count >= 4096) {
                    for (; i < limit16; i += 16) {
                        _mm256_stream_pd(data + i, vVal0);
                        _mm256_stream_pd(data + i + 4, vVal1);
                        _mm256_stream_pd(data + i + 8, vVal2);
                        _mm256_stream_pd(data + i + 12, vVal3);
                        vVal0 = _mm256_add_pd(vVal0, vStep16);
                        vVal1 = _mm256_add_pd(vVal1, vStep16);
                        vVal2 = _mm256_add_pd(vVal2, vStep16);
                        vVal3 = _mm256_add_pd(vVal3, vStep16);
                    }
                    _mm_sfence();
                } else {
                    for (; i < limit16; i += 16) {
                        _mm256_store_pd(data + i, vVal0);
                        _mm256_store_pd(data + i + 4, vVal1);
                        _mm256_store_pd(data + i + 8, vVal2);
                        _mm256_store_pd(data + i + 12, vVal3);
                        vVal0 = _mm256_add_pd(vVal0, vStep16);
                        vVal1 = _mm256_add_pd(vVal1, vStep16);
                        vVal2 = _mm256_add_pd(vVal2, vStep16);
                        vVal3 = _mm256_add_pd(vVal3, vStep16);
                    }
                }
                for (; i < count; ++i) {
                    data[i] = start + (double)i;
                }
#else
                for (int i = 0; i < count; ++i) data[i] = start + i;
#endif
            } else if (step > 0) {
                double v = start;
                for (int i = 0; i < count; ++i, v += step) data[i] = v;
            } else {
                double v = start;
                for (int i = 0; i < count; ++i, v += step) data[i] = v;
            }
            result.syncFastBuf();
        }
        return result; });

    reg("map", [interp](auto args) -> TzdValue
        {
        if (args.size() < 2 || args[0].type != TzdValue::ARRAY) return TzdValue();
        std::vector<TzdValue> result;
        for (const auto& item : args[0].arrVal) {
            std::vector<TzdValue> callArgs = {item};
            result.push_back(interp->callFunction(args[1], callArgs));
        }
        return TzdValue(result); });

    reg("filter", [interp](auto args) -> TzdValue
        {
        if (args.size() < 2 || args[0].type != TzdValue::ARRAY) return TzdValue();
        std::vector<TzdValue> result;
        for (const auto& item : args[0].arrVal) {
            std::vector<TzdValue> callArgs = {item};
            TzdValue r = interp->callFunction(args[1], callArgs);
            if (valToDouble(r) != 0 || r.type == TzdValue::BOOL && r.bVal) result.push_back(item);
        }
        return TzdValue(result); });

    reg("reduce", [interp](auto args) -> TzdValue
        {
        if (args.size() < 2 || args[0].type != TzdValue::ARRAY) return TzdValue();
        TzdValue acc = (args.size() > 2) ? args[2] : (args[0].arrVal.empty() ? TzdValue() : args[0].arrVal[0]);
        size_t startIdx = (args.size() > 2) ? 0 : 1;
        for (size_t i = startIdx; i < args[0].arrVal.size(); ++i) {
            std::vector<TzdValue> callArgs = {acc, args[0].arrVal[i]};
            acc = interp->callFunction(args[1], callArgs);
        }
        return acc; });

    reg("find", [interp](auto args) -> TzdValue
        {
        if (args.size() < 2 || args[0].type != TzdValue::ARRAY) return TzdValue();
        for (const auto& item : args[0].arrVal) {
            std::vector<TzdValue> callArgs = {item};
            TzdValue r = interp->callFunction(args[1], callArgs);
            if (valToDouble(r) != 0 || r.type == TzdValue::BOOL && r.bVal) return item;
        }
        return TzdValue(); });

    reg("includes", [](auto args) -> TzdValue
        {
        if (args.size() < 2 || args[0].type != TzdValue::ARRAY) return TzdValue(false);
        for (const auto& item : args[0].arrVal) {
            if (item.type == TzdValue::STRING && args[1].type == TzdValue::STRING && item.sVal == args[1].sVal) return TzdValue(true);
            if (valToDouble(item) == valToDouble(args[1]) && item.type == args[1].type) return TzdValue(true);
        }
        return TzdValue(false); });

    reg("indexOfArr", [](auto args) -> TzdValue
        {
        if (args.size() < 2 || args[0].type != TzdValue::ARRAY) return TzdValue(-1.0);
        for (size_t i = 0; i < args[0].arrVal.size(); ++i) {
            if (args[0].arrVal[i].type == TzdValue::STRING && args[1].type == TzdValue::STRING && args[0].arrVal[i].sVal == args[1].sVal) return TzdValue((double)i);
            if (valToDouble(args[0].arrVal[i]) == valToDouble(args[1])) return TzdValue((double)i);
        }
        return TzdValue(-1.0); });

    reg("fill", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue();
        int n = (int)valToDouble(args[0]);
        std::vector<TzdValue> result;
        for (int i = 0; i < n; ++i) result.push_back(args[1]);
        return TzdValue(result); });

    reg("flatten", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::ARRAY) return TzdValue();
        std::vector<TzdValue> result;
        std::function<void(const TzdValue&)> flat = [&](const TzdValue& v) {
            if (v.type == TzdValue::ARRAY) { for (const auto& item : v.arrVal) flat(item); }
            else result.push_back(v);
        };
        flat(args[0]);
        return TzdValue(result); });

    reg("zip", [](auto args) -> TzdValue
        {
        if (args.size() < 2 || args[0].type != TzdValue::ARRAY || args[1].type != TzdValue::ARRAY) return TzdValue();
        size_t n = (std::min)(args[0].arrVal.size(), args[1].arrVal.size());
        std::vector<TzdValue> result;
        for (size_t i = 0; i < n; ++i) {
            std::vector<TzdValue> pair = {args[0].arrVal[i], args[1].arrVal[i]};
            result.push_back(TzdValue(pair));
        }
        return TzdValue(result); });

    reg("unique", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::ARRAY) return TzdValue();
        std::vector<TzdValue> result;
        for (const auto& item : args[0].arrVal) {
            bool found = false;
            for (const auto& r : result) {
                if (r.type == TzdValue::STRING && item.type == TzdValue::STRING && r.sVal == item.sVal) { found = true; break; }
                if (valToDouble(r) == valToDouble(item)) { found = true; break; }
            }
            if (!found) result.push_back(item);
        }
        return TzdValue(result); });

    reg("sum", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::ARRAY) return TzdValue(0.0);
        double s = 0;
        for (const auto& item : args[0].arrVal) s += valToDouble(item);
        return TzdValue(s); });

    reg("avg", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::ARRAY || args[0].arrVal.empty()) return TzdValue(0.0);
        double s = 0;
        for (const auto& item : args[0].arrVal) s += valToDouble(item);
        return TzdValue(s / args[0].arrVal.size()); });

    reg("minArr", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::ARRAY || args[0].arrVal.empty()) return TzdValue(0.0);
        double m = valToDouble(args[0].arrVal[0]);
        for (const auto& item : args[0].arrVal) { double v = valToDouble(item); if (v < m) m = v; }
        return TzdValue(m); });

    reg("maxArr", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::ARRAY || args[0].arrVal.empty()) return TzdValue(0.0);
        double m = valToDouble(args[0].arrVal[0]);
        for (const auto& item : args[0].arrVal) { double v = valToDouble(item); if (v > m) m = v; }
        return TzdValue(m); });
}

// ======================== JSON functions ========================
void TzdNativeModule::regJson(TzdInterpreter *interp)
{
    auto reg = [&](std::string name, TzdValue::NativeFuncType f)
    {
        TzdValue v(f);
        v.name = name;
        interp->setGlobalVariable(name, v);
    };

    reg("jsonParse", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::STRING) return TzdValue();
        std::string s = args[0].sVal;
        size_t pos = 0;
        std::function<TzdValue()> parseValue = [&]() -> TzdValue {
            auto skipWs = [&]() { while (pos < s.size() && (s[pos]==' '||s[pos]=='\t'||s[pos]=='\r'||s[pos]=='\n')) ++pos; };
            auto parseString = [&]() -> TzdValue {
                if (s[pos] != '"') return TzdValue();
                ++pos;
                std::string str;
                while (pos < s.size() && s[pos] != '"') {
                    if (s[pos] == '\\' && pos+1 < s.size()) {
                        char c = s[pos+1]; ++pos;
                        switch (c) {
                            case 'n': str += '\n'; break;
                            case 't': str += '\t'; break;
                            case 'r': str += '\r'; break;
                            case '"': str += '"'; break;
                            case '\\': str += '\\'; break;
                            case '/': str += '/'; break;
                            case 'b': str += '\b'; break;
                            case 'f': str += '\f'; break;
                            default: str += c; break;
                        }
                    } else str += s[pos];
                    ++pos;
                }
                if (pos < s.size()) ++pos;
                return TzdValue(str);
            };
            auto parseNumber = [&]() -> TzdValue {
                size_t start = pos;
                if (s[pos]=='-') ++pos;
                while (pos < s.size() && (s[pos]>='0'&&s[pos]<='9'||s[pos]=='.'||s[pos]=='e'||s[pos]=='E'||s[pos]=='+'||s[pos]=='-')) ++pos;
                return TzdValue(std::stod(s.substr(start, pos - start)));
            };
            auto parseBool = [&]() -> TzdValue {
                if (s.substr(pos, 4) == "true") { pos += 4; return TzdValue(true); }
                if (s.substr(pos, 5) == "false") { pos += 5; return TzdValue(false); }
                return TzdValue();
            };
            auto parseNull = [&]() -> TzdValue {
                if (s.substr(pos, 4) == "null") { pos += 4; return TzdValue(); }
                return TzdValue();
            };

            skipWs();
            if (pos >= s.size()) return TzdValue();
            char c = s[pos];
            if (c == '"') return parseString();
            if (c == '{') {
                ++pos; skipWs();
                std::unordered_map<std::string, TzdValue> map;
                if (pos < s.size() && s[pos] == '}') { ++pos; return TzdValue(map); }
                while (pos < s.size()) {
                    skipWs();
                    TzdValue key = parseString();
                    skipWs();
                    if (pos < s.size() && s[pos] == ':') ++pos;
                    TzdValue val = parseValue();
                    map[key.sVal] = val;
                    skipWs();
                    if (pos < s.size() && s[pos] == ',') { ++pos; continue; }
                    if (pos < s.size() && s[pos] == '}') { ++pos; break; }
                    break;
                }
                return TzdValue(map);
            }
            if (c == '[') {
                ++pos; skipWs();
                std::vector<TzdValue> arr;
                if (pos < s.size() && s[pos] == ']') { ++pos; return TzdValue(arr); }
                while (pos < s.size()) {
                    TzdValue val = parseValue();
                    arr.push_back(val);
                    skipWs();
                    if (pos < s.size() && s[pos] == ',') { ++pos; skipWs(); continue; }
                    if (pos < s.size() && s[pos] == ']') { ++pos; break; }
                    break;
                }
                return TzdValue(arr);
            }
            if (c == '-' || (c >= '0' && c <= '9')) return parseNumber();
            if (c == 't' || c == 'f') return parseBool();
            if (c == 'n') return parseNull();
            return TzdValue();
        };
        try { return parseValue(); } catch (...) { return TzdValue(); } });

    reg("jsonStringify", [interp](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("null");
        std::function<std::string(const TzdValue&)> stringify = [&](const TzdValue& val) -> std::string {
            switch (val.type) {
                case TzdValue::NONE: return "null";
                case TzdValue::BOOL: return val.bVal ? "true" : "false";
                case TzdValue::INT: case TzdValue::DOUBLE: case TzdValue::FLOAT:
                case TzdValue::LONG: case TzdValue::UINT: case TzdValue::ULONG:
                    { std::ostringstream ss; ss << valToDouble(val); return ss.str(); }
                case TzdValue::STRING: {
                    std::string r = "\"";
                    for (char c : val.sVal) {
                        switch (c) {
                            case '"': r += "\\\""; break;
                            case '\\': r += "\\\\"; break;
                            case '\n': r += "\\n"; break;
                            case '\t': r += "\\t"; break;
                            case '\r': r += "\\r"; break;
                            default: r += c; break;
                        }
                    }
                    r += "\""; return r;
                }
                case TzdValue::ARRAY: {
                    std::string r = "[";
                    for (size_t i = 0; i < val.arrVal.size(); ++i) {
                        if (i > 0) r += ",";
                        r += stringify(val.arrVal[i]);
                    }
                    r += "]"; return r;
                }
                case TzdValue::MAP: {
                    std::string r = "{";
                    bool first = true;
                    for (const auto& [k, v] : val.mapVal) {
                        if (!first) r += ",";
                        first = false;
                        r += "\"" + k + "\":" + stringify(v);
                    }
                    r += "}"; return r;
                }
                default: return "null";
            }
        };
        return TzdValue(stringify(args[0])); });
}

// ======================== File system functions ========================
void TzdNativeModule::regFileSystem(TzdInterpreter *interp)
{
    auto reg = [&](std::string name, TzdValue::NativeFuncType f)
    {
        TzdValue v(f);
        v.name = name;
        interp->setGlobalVariable(name, v);
    };

    reg("fileExists", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(false);
        return TzdValue(fs::exists(args[0].sVal) && fs::is_regular_file(args[0].sVal)); });

    reg("dirExists", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(false);
        return TzdValue(fs::exists(args[0].sVal) && fs::is_directory(args[0].sVal)); });

    reg("listDir", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        std::string path = args[0].sVal;
        if (!fs::exists(path)) return TzdValue();
        std::vector<TzdValue> result;
        try {
            for (const auto& entry : fs::directory_iterator(path)) {
                std::unordered_map<std::string, TzdValue> item;
                item["name"] = TzdValue(entry.path().filename().string());
                item["isDir"] = TzdValue(entry.is_directory());
                item["isFile"] = TzdValue(entry.is_regular_file());
                item["size"] = TzdValue((double)(entry.is_regular_file() ? fs::file_size(entry.path()) : 0));
                result.push_back(TzdValue(item));
            }
        } catch (...) {}
        return TzdValue(result); });

    reg("makeDir", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(false);
        try { return TzdValue(fs::create_directories(args[0].sVal)); }
        catch (...) { return TzdValue(false); } });

    reg("removeFile", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(false);
        try { return TzdValue(fs::remove(args[0].sVal)); }
        catch (...) { return TzdValue(false); } });

    reg("removeDir", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(false);
        try { return TzdValue(fs::remove_all(args[0].sVal) > 0); }
        catch (...) { return TzdValue(false); } });

    reg("copyFile", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue(false);
        try { fs::copy_file(args[0].sVal, args[1].sVal, fs::copy_options::overwrite_existing); return TzdValue(true); }
        catch (...) { return TzdValue(false); } });

    reg("moveFile", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue(false);
        try { fs::rename(args[0].sVal, args[1].sVal); return TzdValue(true); }
        catch (...) { return TzdValue(false); } });

    reg("fileSize", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0.0);
        try { if (fs::exists(args[0].sVal)) return TzdValue((double)fs::file_size(args[0].sVal)); }
        catch (...) {}
        return TzdValue(0.0); });

    reg("currentDir", [](auto args) -> TzdValue
        {
        try { return TzdValue(fs::current_path().string()); }
        catch (...) { return TzdValue(""); } });

    reg("changeDir", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(false);
        try { fs::current_path(args[0].sVal); return TzdValue(true); }
        catch (...) { return TzdValue(false); } });

    reg("appendFile", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue(false);
        std::ofstream f(args[0].sVal, std::ios::app);
        if (!f) return TzdValue(false);
        f << args[1].sVal;
        return TzdValue(true); });

    reg("readLines", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        std::ifstream f(args[0].sVal);
        if (!f) return TzdValue();
        std::vector<TzdValue> lines;
        std::string line;
        while (std::getline(f, line)) lines.push_back(TzdValue(line));
        return TzdValue(lines); });

    reg("writeLines", [](auto args) -> TzdValue
        {
        if (args.size() < 2 || args[1].type != TzdValue::ARRAY) return TzdValue(false);
        std::ofstream f(args[0].sVal);
        if (!f) return TzdValue(false);
        for (const auto& line : args[1].arrVal) {
            if (line.type == TzdValue::STRING) f << line.sVal;
            else f << valToDouble(line);
            f << "\n";
        }
        return TzdValue(true); });
}

// ======================== Conversion functions ========================
void TzdNativeModule::regConv(TzdInterpreter *interp)
{
    auto reg = [&](std::string name, TzdValue::NativeFuncType f)
    {
        TzdValue v(f);
        v.name = name;
        interp->setGlobalVariable(name, v);
    };

    reg("toFixed", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("0");
        int digits = (args.size() > 1) ? (int)valToDouble(args[1]) : 2;
        std::ostringstream ss;
        ss << std::fixed << std::setprecision(digits) << valToDouble(args[0]);
        return TzdValue(ss.str()); });

    reg("toPrecision", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("0");
        int prec = (args.size() > 1) ? (int)valToDouble(args[1]) : 6;
        std::ostringstream ss;
        ss << std::setprecision(prec) << valToDouble(args[0]);
        return TzdValue(ss.str()); });

    reg("parseFloat", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0.0);
        try { return TzdValue(std::stod(args[0].sVal)); }
        catch (...) { return TzdValue(0.0); } });

    reg("isFinite", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(false);
        return TzdValue(std::isfinite(valToDouble(args[0]))); });

    reg("isNaN", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(true);
        return TzdValue(std::isnan(valToDouble(args[0]))); });

    reg("toBool", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(false);
        if (args[0].type == TzdValue::STRING) return TzdValue(args[0].sVal == "true" || args[0].sVal == "1");
        if (args[0].type == TzdValue::BOOL) return args[0];
        return TzdValue(valToDouble(args[0]) != 0); });

    reg("toInt", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0LL);
        if (args[0].type == TzdValue::STRING) { try { return TzdValue((long long)std::stoll(args[0].sVal)); } catch (...) { return TzdValue(0LL); } }
        return TzdValue((long long)valToDouble(args[0])); });

    reg("valToInt", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0LL);
        if (args[0].type == TzdValue::STRING) { try { return TzdValue((long long)std::stoll(args[0].sVal)); } catch (...) { return TzdValue(0LL); } }
        return TzdValue((long long)valToDouble(args[0])); });

    auto toDoubleNativeFn = [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0.0);
        return TzdValue(valToDouble(args[0])); };
    reg("toDouble", toDoubleNativeFn);
    reg("toFloat", toDoubleNativeFn);
    reg("valToDouble", toDoubleNativeFn);

    reg("toHex", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("0");
        std::ostringstream ss;
        ss << std::hex << (long long)valToDouble(args[0]);
        return TzdValue(ss.str()); });

    reg("fromHex", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0.0);
        try { return TzdValue((double)std::stoll(args[0].sVal, nullptr, 16)); }
        catch (...) { return TzdValue(0.0); } });

    reg("toBinary", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("0");
        long long val = (long long)valToDouble(args[0]);
        if (val == 0) return TzdValue("0");
        std::string bin;
        while (val > 0) { bin = std::to_string(val & 1) + bin; val >>= 1; }
        return TzdValue(bin); });

    reg("fromBinary", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0.0);
        try { return TzdValue((double)std::stoll(args[0].sVal, nullptr, 2)); }
        catch (...) { return TzdValue(0.0); } });

    reg("charCode", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].sVal.empty()) return TzdValue(0.0);
        return TzdValue((double)(unsigned char)args[0].sVal[0]); });

    reg("fromCharCode", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("");
        int code = (int)valToDouble(args[0]);
        return TzdValue(std::string(1, (char)code)); });
}

// ======================== Extra math functions ========================
void TzdNativeModule::regExtraMath(TzdInterpreter *interp)
{
    auto reg = [&](std::string name, TzdValue::NativeFuncType f)
    {
        TzdValue v(f);
        v.name = name;
        interp->setGlobalVariable(name, v);
    };

    reg("atan2", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue(0.0);
        return TzdValue(std::atan2(valToDouble(args[0]), valToDouble(args[1]))); });

    reg("hypot", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue(0.0);
        return TzdValue(std::hypot(valToDouble(args[0]), valToDouble(args[1]))); });

    reg("min", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0.0);
        double m = valToDouble(args[0]);
        for (size_t i = 1; i < args.size(); ++i) { double v = valToDouble(args[i]); if (v < m) m = v; }
        return TzdValue(m); });

    reg("max", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0.0);
        double m = valToDouble(args[0]);
        for (size_t i = 1; i < args.size(); ++i) { double v = valToDouble(args[i]); if (v > m) m = v; }
        return TzdValue(m); });

    reg("gcd", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue(0.0);
        long long a = std::abs((long long)valToDouble(args[0]));
        long long b = std::abs((long long)valToDouble(args[1]));
        while (b) { long long t = b; b = a % b; a = t; }
        return TzdValue((double)a); });

    reg("lcm", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue(0.0);
        long long a = std::abs((long long)valToDouble(args[0]));
        long long b = std::abs((long long)valToDouble(args[1]));
        if (a == 0 || b == 0) return TzdValue(0.0);
        long long g = a; long long bb = b;
        while (bb) { long long t = bb; bb = g % bb; g = t; }
        return TzdValue((double)(a / g * b)); });

    reg("isPrime", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(false);
        long long n = (long long)valToDouble(args[0]);
        if (n < 2) return TzdValue(false);
        if (n < 4) return TzdValue(true);
        if (n % 2 == 0 || n % 3 == 0) return TzdValue(false);
        for (long long i = 5; i * i <= n; i += 6) {
            if (n % i == 0 || n % (i + 2) == 0) return TzdValue(false);
        }
        return TzdValue(true); });

    reg("random", [](auto args) -> TzdValue
        {
        static std::mt19937_64 gen(std::random_device{}());
        std::uniform_real_distribution<double> dist(0.0, 1.0);
        return TzdValue(dist(gen)); });

    reg("randomInt", [](auto args) -> TzdValue
        {
        static std::mt19937_64 gen(std::random_device{}());
        int lo = (args.size() > 0) ? (int)valToDouble(args[0]) : 0;
        int hi = (args.size() > 1) ? (int)valToDouble(args[1]) : lo;
        if (lo > hi) std::swap(lo, hi);
        std::uniform_int_distribution<int> dist(lo, hi);
        return TzdValue((double)dist(gen)); });

    reg("randomSeed", [](auto args) -> TzdValue
        {
        unsigned int seed = (unsigned int)valToDouble(args[0]);
        srand(seed);
        return TzdValue(); });

    reg("degrees", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0.0);
        return TzdValue(valToDouble(args[0]) * 180.0 / 3.14159265358979323846); });

    reg("radians", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0.0);
        return TzdValue(valToDouble(args[0]) * 3.14159265358979323846 / 180.0); });

    reg("log2", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0.0);
        return TzdValue(std::log2(valToDouble(args[0]))); });

    reg("logBase", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue(0.0);
        double x = valToDouble(args[0]), b = valToDouble(args[1]);
        if (x <= 0 || b <= 0 || b == 1) return TzdValue(0.0);
        return TzdValue(std::log(x) / std::log(b)); });

    reg("erf", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0.0);
        return TzdValue(std::erf(valToDouble(args[0]))); });

    reg("tgamma", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0.0);
        return TzdValue(std::tgamma(valToDouble(args[0]))); });

    reg("sign", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0.0);
        double v = valToDouble(args[0]);
        return TzdValue(v > 0 ? 1.0 : (v < 0 ? -1.0 : 0.0)); });

    reg("clamp", [](auto args) -> TzdValue
        {
        if (args.size() < 3) return TzdValue();
        double v = valToDouble(args[0]);
        double lo = valToDouble(args[1]);
        double hi = valToDouble(args[2]);
        return TzdValue(v < lo ? lo : (v > hi ? hi : v)); });

    reg("lerp", [](auto args) -> TzdValue
        {
        if (args.size() < 3) return TzdValue();
        double a = valToDouble(args[0]);
        double b = valToDouble(args[1]);
        double t = valToDouble(args[2]);
        return TzdValue(a + (b - a) * t); });

    reg("sum", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0.0);
        if (args[0].type == TzdValue::ARRAY) {
            double s = 0;
            for (const auto& item : args[0].arrVal) s += valToDouble(item);
            return TzdValue(s);
        }
        double s = 0;
        for (const auto& arg : args) s += valToDouble(arg);
        return TzdValue(s); });

    reg("PI", [](auto args) -> TzdValue
        { return TzdValue(3.14159265358979323846); });
    reg("E", [](auto args) -> TzdValue
        { return TzdValue(2.71828182845904523536); });
    reg("INF", [](auto args) -> TzdValue
        { return TzdValue(std::numeric_limits<double>::infinity()); });
    reg("NAN", [](auto args) -> TzdValue
        { return TzdValue(std::numeric_limits<double>::quiet_NaN()); });

    // --- BIGINT (arbitrary precision integer) functions ---
    // bigint(x): convert any numeric value to BIGINT
    reg("bigint", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        const TzdValue& v = args[0];
        if (v.type == TzdValue::BIGINT) return v;
        std::string s;
        if (v.type == TzdValue::STRING) s = v.sVal;
        else if (v.type == TzdValue::ULONG) s = std::to_string(v.ulVal);
        else if (v.type == TzdValue::DOUBLE || v.type == TzdValue::FLOAT) {
            double d = v.dVal;
            s = std::to_string((long long)d);
        } else s = std::to_string(v.lVal);
        TzdValue r; r.type = TzdValue::BIGINT; r.sVal = s;
        return r; });

    // bigintFactorial(n): factorial using arbitrary precision
    reg("bigintFactorial", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(1LL);
        long long n = (long long)TzdInterpreter::getAsDoubleInternal(args[0]);
        if (n < 0) return TzdValue(0LL);
        if (n <= 1) { TzdValue r; r.type = TzdValue::BIGINT; r.sVal = "1"; return r; }
        // Safety: factorial(n) has roughly n*log10(n) digits.
        // Reject if n is so large the result would exceed the digit limit.
        // factorial(1000000) ≈ 5.5M digits, factorial(10000000) ≈ 65M digits.
        if (n > 1000000) {
            TzdValue r; r.type = TzdValue::BIGINT; r.sVal = "inf"; return r;
        }
        std::string result = "1";
        for (long long i = 2; i <= n; ++i) {
            result = bigint_mul(result, std::to_string(i));
            if (result == "inf" || bigint_too_large(result.size())) {
                TzdValue r; r.type = TzdValue::BIGINT; r.sVal = "inf"; return r;
            }
        }
        TzdValue r; r.type = TzdValue::BIGINT; r.sVal = result;
        return r; });

    // setBigIntMaxDigits(n): configure the maximum digit count for BIGINT results
    reg("setBigIntMaxDigits", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0LL);
        long long n = (long long)TzdInterpreter::getAsDoubleInternal(args[0]);
        setBigIntMaxDigits((size_t)n);
        return TzdValue((long long)getBigIntMaxDigits()); });

    // getBigIntMaxDigits(): get the current BIGINT digit limit
    reg("getBigIntMaxDigits", [](auto args) -> TzdValue
        { return TzdValue((long long)getBigIntMaxDigits()); });

    // powmod(base, exp, mod): modular exponentiation
    reg("powmod", [](auto args) -> TzdValue
        {
        if (args.size() < 3) return TzdValue(0LL);
        std::string base = to_bigint_str(args[0]);
        std::string exp = to_bigint_str(args[1]);
        std::string mod = to_bigint_str(args[2]);
        std::string r = bigint_powmod(base, exp, mod);
        TzdValue v; v.type = TzdValue::BIGINT; v.sVal = r;
        return v; });

    // isBigint(x): check if value is BIGINT type
    reg("isBigint", [](auto args) -> TzdValue
        { return TzdValue(!args.empty() && args[0].type == TzdValue::BIGINT); });

    // bigintGcd(a, b): greatest common divisor using big integers
    reg("bigintGcd", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue(0LL);
        std::string a = bigint_abs(to_bigint_str(args[0]));
        std::string b = bigint_abs(to_bigint_str(args[1]));
        while (b != "0") {
            std::string r = bigint_divmod_abs(a, b, true);
            a = b; b = r;
        }
        TzdValue v; v.type = TzdValue::BIGINT; v.sVal = a.empty() ? "0" : a;
        return v; });

    // --- RATIONAL (exact fraction) functions ---
    // rational(num, den): create an exact fraction
    reg("rational", [](auto args) -> TzdValue
        {
        if (args.size() < 2) {
            // Single arg: convert number to rational
            if (args.empty()) return TzdValue();
            std::string s = to_rational_str(args[0]);
            TzdValue v; v.type = (s.find('/') != std::string::npos) ? TzdValue::RATIONAL : TzdValue::BIGINT; v.sVal = s;
            return v;
        }
        return make_rational(to_bigint_str(args[0]), to_bigint_str(args[1])); });

    // toFraction(x): convert a double to an exact fraction
    reg("toFraction", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        const TzdValue& v = args[0];
        if (v.type == TzdValue::RATIONAL) return v;
        if (v.type == TzdValue::BIGINT) return v;
        // Convert double to fraction using continued fraction approximation
        double d = TzdInterpreter::getAsDoubleInternal(v);
        bool neg = d < 0;
        d = std::abs(d);
        // Continued fraction algorithm for exact representation
        long long num = 1, den = 1;
        double intPart = std::floor(d);
        double frac = d - intPart;
        if (frac < 1e-15) {
            num = (long long)intPart; den = 1;
        } else {
            // Simple approach: multiply by power of 10 until integer
            long long n = (long long)(d * 1000000LL + 0.5);
            long long d2 = 1000000LL;
            // Reduce by GCD
            auto gcd = [](long long a, long long b) { while (b) { a %= b; std::swap(a, b); } return a; };
            long long g = gcd(n, d2);
            num = n / g; den = d2 / g;
        }
        if (neg) num = -num;
        return make_rational(std::to_string(num), std::to_string(den)); });

    // rationalAdd(a, b): exact fraction addition
    reg("rationalAdd", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue();
        std::string r = rational_add(to_rational_str(args[0]), to_rational_str(args[1]));
        TzdValue v; v.type = (r.find('/') != std::string::npos) ? TzdValue::RATIONAL : TzdValue::BIGINT; v.sVal = r;
        return v; });

    // rationalMul(a, b): exact fraction multiplication
    reg("rationalMul", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue();
        std::string r = rational_mul(to_rational_str(args[0]), to_rational_str(args[1]));
        TzdValue v; v.type = (r.find('/') != std::string::npos) ? TzdValue::RATIONAL : TzdValue::BIGINT; v.sVal = r;
        return v; });

    // Additional Rational operations
    reg("rationalSub", [](auto args) -> TzdValue {
        if (args.size() < 2) return TzdValue();
        std::string r = rational_sub(to_rational_str(args[0]), to_rational_str(args[1]));
        TzdValue v; v.type = (r.find('/') != std::string::npos) ? TzdValue::RATIONAL : TzdValue::BIGINT; v.sVal = r;
        return v; });

    reg("rationalDiv", [](auto args) -> TzdValue {
        if (args.size() < 2) return TzdValue();
        std::string r = rational_div(to_rational_str(args[0]), to_rational_str(args[1]));
        TzdValue v; v.type = (r.find('/') != std::string::npos) ? TzdValue::RATIONAL : TzdValue::BIGINT; v.sVal = r;
        return v; });

    reg("rationalCompare", [](auto args) -> TzdValue {
        if (args.size() < 2) return TzdValue(0LL);
        return TzdValue((long long)rational_compare(to_rational_str(args[0]), to_rational_str(args[1]))); });

    reg("rationalNum", [](auto args) -> TzdValue {
        if (args.empty()) return make_bigint("0");
        std::string num, den;
        rational_parse(to_rational_str(args[0]), num, den);
        return make_bigint(num); });

    reg("rationalDen", [](auto args) -> TzdValue {
        if (args.empty()) return make_bigint("1");
        std::string num, den;
        rational_parse(to_rational_str(args[0]), num, den);
        return make_bigint(den); });

    // --- Additional BigInt native arithmetic & utility functions ---
    auto biAddFunc = [](auto args) -> TzdValue {
        if (args.size() < 2) return args.empty() ? make_bigint("0") : make_bigint(to_bigint_str(args[0]));
        return make_bigint(bigint_add(to_bigint_str(args[0]), to_bigint_str(args[1])));
    };
    reg("biAdd", biAddFunc);
    reg("bigintAdd", biAddFunc);

    auto biSubFunc = [](auto args) -> TzdValue {
        if (args.size() < 2) return args.empty() ? make_bigint("0") : make_bigint(bigint_sub("0", to_bigint_str(args[0])));
        return make_bigint(bigint_sub(to_bigint_str(args[0]), to_bigint_str(args[1])));
    };
    reg("biSub", biSubFunc);
    reg("bigintSub", biSubFunc);

    auto biMulFunc = [](auto args) -> TzdValue {
        if (args.size() < 2) return args.empty() ? make_bigint("0") : make_bigint(to_bigint_str(args[0]));
        return make_bigint(bigint_mul(to_bigint_str(args[0]), to_bigint_str(args[1])));
    };
    reg("biMul", biMulFunc);
    reg("bigintMul", biMulFunc);

    auto biDivFunc = [](auto args) -> TzdValue {
        if (args.size() < 2) return make_bigint("0");
        std::string b = to_bigint_str(args[1]);
        if (b == "0" || b == "-0") throw std::runtime_error("BigInt 除以零错误");
        return make_bigint(bigint_div(to_bigint_str(args[0]), b));
    };
    reg("biDiv", biDivFunc);
    reg("bigintDiv", biDivFunc);

    auto biModFunc = [](auto args) -> TzdValue {
        if (args.size() < 2) return make_bigint("0");
        std::string b = to_bigint_str(args[1]);
        if (b == "0" || b == "-0") throw std::runtime_error("BigInt 模零错误");
        return make_bigint(bigint_mod(to_bigint_str(args[0]), b));
    };
    reg("biMod", biModFunc);
    reg("bigintMod", biModFunc);

    auto biPowFunc = [](auto args) -> TzdValue {
        if (args.size() < 2) return make_bigint("1");
        return make_bigint(bigint_pow(to_bigint_str(args[0]), to_bigint_str(args[1])));
    };
    reg("biPow", biPowFunc);
    reg("bigintPow", biPowFunc);

    auto biPowModFunc = [](auto args) -> TzdValue {
        if (args.size() < 3) return make_bigint("0");
        return make_bigint(bigint_powmod(to_bigint_str(args[0]), to_bigint_str(args[1]), to_bigint_str(args[2])));
    };
    reg("biPowMod", biPowModFunc);
    reg("bigintPowMod", biPowModFunc);

    auto biAndFunc = [](auto args) -> TzdValue {
        if (args.size() < 2) return make_bigint("0");
        return make_bigint(bigint_and(to_bigint_str(args[0]), to_bigint_str(args[1])));
    };
    reg("biAnd", biAndFunc);
    reg("bigintAnd", biAndFunc);

    auto biOrFunc = [](auto args) -> TzdValue {
        if (args.size() < 2) return make_bigint("0");
        return make_bigint(bigint_or(to_bigint_str(args[0]), to_bigint_str(args[1])));
    };
    reg("biOr", biOrFunc);
    reg("bigintOr", biOrFunc);

    auto biXorFunc = [](auto args) -> TzdValue {
        if (args.size() < 2) return make_bigint("0");
        return make_bigint(bigint_xor(to_bigint_str(args[0]), to_bigint_str(args[1])));
    };
    reg("biXor", biXorFunc);
    reg("bigintXor", biXorFunc);

    auto biNotFunc = [](auto args) -> TzdValue {
        if (args.empty()) return make_bigint("0");
        return make_bigint(bigint_not(to_bigint_str(args[0])));
    };
    reg("biNot", biNotFunc);
    reg("bigintNot", biNotFunc);

    auto biShlFunc = [](auto args) -> TzdValue {
        if (args.size() < 2) return make_bigint("0");
        return make_bigint(bigint_shl(to_bigint_str(args[0]), (int64_t)valToDouble(args[1])));
    };
    reg("biShl", biShlFunc);
    reg("bigintShl", biShlFunc);

    auto biShrFunc = [](auto args) -> TzdValue {
        if (args.size() < 2) return make_bigint("0");
        return make_bigint(bigint_shr(to_bigint_str(args[0]), (int64_t)valToDouble(args[1])));
    };
    reg("biShr", biShrFunc);
    reg("bigintShr", biShrFunc);

    auto biAbsFunc = [](auto args) -> TzdValue {
        if (args.empty()) return make_bigint("0");
        return make_bigint(bigint_abs(to_bigint_str(args[0])));
    };
    reg("biAbs", biAbsFunc);
    reg("bigintAbs", biAbsFunc);

    auto biCompareFunc = [](auto args) -> TzdValue {
        if (args.size() < 2) return TzdValue(0LL);
        return TzdValue((long long)bigint_compare(to_bigint_str(args[0]), to_bigint_str(args[1])));
    };
    reg("biCompare", biCompareFunc);
    reg("bigintCompare", biCompareFunc);

    auto biGcdFunc = [](auto args) -> TzdValue {
        if (args.size() < 2) return TzdValue(0LL);
        std::string a = bigint_abs(to_bigint_str(args[0]));
        std::string b = bigint_abs(to_bigint_str(args[1]));
        while (b != "0") {
            std::string r = bigint_divmod_abs(a, b, true);
            a = b; b = r;
        }
        return make_bigint(a.empty() ? "0" : a);
    };
    reg("biGcd", biGcdFunc);

    auto biLcmFunc = [](auto args) -> TzdValue {
        if (args.size() < 2) return make_bigint("0");
        std::string a = bigint_abs(to_bigint_str(args[0]));
        std::string b = bigint_abs(to_bigint_str(args[1]));
        if (a == "0" || b == "0") return make_bigint("0");
        std::string ga = a, gb = b;
        while (gb != "0") {
            std::string r = bigint_divmod_abs(ga, gb, true);
            ga = gb; gb = r;
        }
        if (ga == "0") return make_bigint("0");
        std::string q = bigint_div(a, ga);
        return make_bigint(bigint_mul(q, b));
    };
    reg("biLcm", biLcmFunc);
    reg("bigintLcm", biLcmFunc);

    auto biIsProbablePrimeFunc = [](auto args) -> TzdValue {
        if (args.empty()) return TzdValue(false);
        int rounds = (args.size() > 1) ? (int)valToDouble(args[1]) : 20;
        return TzdValue(bigint_is_probable_prime(to_bigint_str(args[0]), rounds));
    };
    reg("biIsProbablePrime", biIsProbablePrimeFunc);
    reg("bigintIsProbablePrime", biIsProbablePrimeFunc);

    auto biToStringFunc = [](auto args) -> TzdValue {
        if (args.empty()) return TzdValue("0");
        return TzdValue(to_bigint_str(args[0]));
    };
    reg("biToString", biToStringFunc);
    reg("bigintToString", biToStringFunc);

    // --- BIGFLOAT (arbitrary precision floating-point) functions ---
    reg("bigfloat", [](auto args) -> TzdValue
        {
        if (args.empty()) return make_bigfloat("0.0");
        return make_bigfloat(to_bigfloat_str(args[0])); });

    reg("toBigFloat", [](auto args) -> TzdValue
        {
        if (args.empty()) return make_bigfloat("0.0");
        return make_bigfloat(to_bigfloat_str(args[0])); });

    reg("isBigfloat", [](auto args) -> TzdValue
        { return TzdValue(!args.empty() && args[0].type == TzdValue::BIGFLOAT); });

    reg("setBigFloatPrecision", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue((long long)getBigFloatPrecision());
        long long bits = (long long)TzdInterpreter::getAsDoubleInternal(args[0]);
        setBigFloatPrecision((size_t)bits);
        return TzdValue((long long)getBigFloatPrecision()); });

    reg("getBigFloatPrecision", [](auto args) -> TzdValue
        { return TzdValue((long long)getBigFloatPrecision()); });

    reg("setBigFloatMaxPrecision", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue((long long)getBigFloatMaxPrecision());
        long long bits = (long long)TzdInterpreter::getAsDoubleInternal(args[0]);
        setBigFloatMaxPrecision((size_t)bits);
        return TzdValue((long long)getBigFloatMaxPrecision()); });

    reg("getBigFloatMaxPrecision", [](auto args) -> TzdValue
        { return TzdValue((long long)getBigFloatMaxPrecision()); });

    reg("bfAdd", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue();
        size_t p = (args.size() > 2) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[2]) : 0;
        return make_bigfloat(bigfloat_add(to_bigfloat_str(args[0]), to_bigfloat_str(args[1]), p)); });

    reg("bfSub", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue();
        size_t p = (args.size() > 2) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[2]) : 0;
        return make_bigfloat(bigfloat_sub(to_bigfloat_str(args[0]), to_bigfloat_str(args[1]), p)); });

    reg("bfMul", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue();
        size_t p = (args.size() > 2) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[2]) : 0;
        return make_bigfloat(bigfloat_mul(to_bigfloat_str(args[0]), to_bigfloat_str(args[1]), p)); });

    reg("bfDiv", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue();
        size_t p = (args.size() > 2) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[2]) : 0;
        return make_bigfloat(bigfloat_div(to_bigfloat_str(args[0]), to_bigfloat_str(args[1]), p)); });

    reg("bfPow", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue();
        size_t p = (args.size() > 2) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[2]) : 0;
        return make_bigfloat(bigfloat_pow(to_bigfloat_str(args[0]), to_bigfloat_str(args[1]), p)); });

    reg("bfSqrt", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        size_t p = (args.size() > 1) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[1]) : 0;
        return make_bigfloat(bigfloat_sqrt(to_bigfloat_str(args[0]), p)); });

    reg("bfCbrt", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        size_t p = (args.size() > 1) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[1]) : 0;
        return make_bigfloat(bigfloat_cbrt(to_bigfloat_str(args[0]), p)); });

    reg("bfHypot", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue();
        size_t p = (args.size() > 2) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[2]) : 0;
        return make_bigfloat(bigfloat_hypot(to_bigfloat_str(args[0]), to_bigfloat_str(args[1]), p)); });

    reg("bfExp", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        size_t p = (args.size() > 1) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[1]) : 0;
        return make_bigfloat(bigfloat_exp(to_bigfloat_str(args[0]), p)); });

    reg("bfLog", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        size_t p = (args.size() > 1) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[1]) : 0;
        return make_bigfloat(bigfloat_log(to_bigfloat_str(args[0]), p)); });

    reg("bfLog10", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        size_t p = (args.size() > 1) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[1]) : 0;
        return make_bigfloat(bigfloat_log10(to_bigfloat_str(args[0]), p)); });

    reg("bfLog2", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        size_t p = (args.size() > 1) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[1]) : 0;
        return make_bigfloat(bigfloat_log2(to_bigfloat_str(args[0]), p)); });

    reg("bfSin", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        size_t p = (args.size() > 1) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[1]) : 0;
        return make_bigfloat(bigfloat_sin(to_bigfloat_str(args[0]), p)); });

    reg("bfCos", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        size_t p = (args.size() > 1) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[1]) : 0;
        return make_bigfloat(bigfloat_cos(to_bigfloat_str(args[0]), p)); });

    reg("bfTan", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        size_t p = (args.size() > 1) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[1]) : 0;
        return make_bigfloat(bigfloat_tan(to_bigfloat_str(args[0]), p)); });

    reg("bfAsin", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        size_t p = (args.size() > 1) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[1]) : 0;
        return make_bigfloat(bigfloat_asin(to_bigfloat_str(args[0]), p)); });

    reg("bfAcos", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        size_t p = (args.size() > 1) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[1]) : 0;
        return make_bigfloat(bigfloat_acos(to_bigfloat_str(args[0]), p)); });

    reg("bfAtan", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        size_t p = (args.size() > 1) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[1]) : 0;
        return make_bigfloat(bigfloat_atan(to_bigfloat_str(args[0]), p)); });

    reg("bfAtan2", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue();
        size_t p = (args.size() > 2) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[2]) : 0;
        return make_bigfloat(bigfloat_atan2(to_bigfloat_str(args[0]), to_bigfloat_str(args[1]), p)); });

    reg("bfSinh", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        size_t p = (args.size() > 1) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[1]) : 0;
        return make_bigfloat(bigfloat_sinh(to_bigfloat_str(args[0]), p)); });

    reg("bfCosh", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        size_t p = (args.size() > 1) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[1]) : 0;
        return make_bigfloat(bigfloat_cosh(to_bigfloat_str(args[0]), p)); });

    reg("bfTanh", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        size_t p = (args.size() > 1) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[1]) : 0;
        return make_bigfloat(bigfloat_tanh(to_bigfloat_str(args[0]), p)); });

    reg("bfGamma", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        size_t p = (args.size() > 1) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[1]) : 0;
        return make_bigfloat(bigfloat_gamma(to_bigfloat_str(args[0]), p)); });

    reg("bfZeta", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        size_t p = (args.size() > 1) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[1]) : 0;
        return make_bigfloat(bigfloat_zeta(to_bigfloat_str(args[0]), p)); });

    reg("bfPi", [](auto args) -> TzdValue
        {
        size_t p = !args.empty() ? (size_t)TzdInterpreter::getAsDoubleInternal(args[0]) : 0;
        return make_bigfloat(bigfloat_pi(p)); });

    reg("bfPiDigits", [](auto args) -> TzdValue
        {
        size_t d = !args.empty() ? (size_t)TzdInterpreter::getAsDoubleInternal(args[0]) : 78;
        return make_bigfloat(bigfloat_pi_digits(d)); });

    reg("bfE", [](auto args) -> TzdValue
        {
        size_t p = !args.empty() ? (size_t)TzdInterpreter::getAsDoubleInternal(args[0]) : 0;
        return make_bigfloat(bigfloat_e(p)); });

    reg("bfFloor", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        size_t p = (args.size() > 1) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[1]) : 0;
        return make_bigfloat(bigfloat_floor(to_bigfloat_str(args[0]), p)); });

    reg("bfCeil", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        size_t p = (args.size() > 1) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[1]) : 0;
        return make_bigfloat(bigfloat_ceil(to_bigfloat_str(args[0]), p)); });

    reg("bfRound", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        size_t p = (args.size() > 1) ? (size_t)TzdInterpreter::getAsDoubleInternal(args[1]) : 0;
        return make_bigfloat(bigfloat_round(to_bigfloat_str(args[0]), p)); });

    reg("bfAbs", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        return make_bigfloat(bigfloat_abs(to_bigfloat_str(args[0]))); });

    reg("bfCompare", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue(0LL);
        return TzdValue((long long)bigfloat_compare(to_bigfloat_str(args[0]), to_bigfloat_str(args[1]))); });

    reg("bfToString", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("");
        return TzdValue(to_bigfloat_str(args[0])); });

    reg("str", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("");
        if (args[0].type == TzdValue::STRING) return args[0];
        std::string s;
        TzdInterpreter::appendValueToString(s, args[0]);
        return TzdValue(s); });

    reg("type", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("None");
        return TzdValue(getTzdValueTypeName(args[0])); });

    reg("typeof", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("None");
        return TzdValue(getTzdValueTypeName(args[0])); });

    reg("typeName", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("None");
        return TzdValue(getTzdValueTypeName(args[0])); });

    reg("getType", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("None");
        return TzdValue(getTzdValueTypeName(args[0])); });
}

// ============================================================================
// Extended Standard Library — datetime, encoding, environment, utilities
// ============================================================================
void TzdNativeModule::regExtended(TzdInterpreter *interp)
{
    auto reg = [&](std::string name, TzdValue::NativeFuncType f)
    {
        TzdValue v(f);
        v.name = name;
        interp->setGlobalVariable(name, v);
    };

    // ---- DateTime functions ----
    reg("now", [](auto args) -> TzdValue
        {
        auto now = std::chrono::system_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch());
        return TzdValue((double)ms.count()); });

    reg("timestamp", [](auto args) -> TzdValue
        {
        auto now = std::chrono::system_clock::now();
        auto secs = std::chrono::duration_cast<std::chrono::seconds>(now.time_since_epoch());
        return TzdValue((double)secs.count()); });

    reg("formatTime", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("");
        double ts = valToDouble(args[0]);
        std::string fmt = (args.size() > 1) ? args[1].sVal : "%Y-%m-%d %H:%M:%S";
        time_t rawtime = (time_t)ts / 1000;
        struct tm timeinfo;
        localtime_s(&timeinfo, &rawtime);
        char buffer[256];
        strftime(buffer, sizeof(buffer), fmt.c_str(), &timeinfo);
        return TzdValue(std::string(buffer)); });

    reg("dateParts", [](auto args) -> TzdValue
        {
        double ts = args.empty() ? (double)std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count() : valToDouble(args[0]);
        time_t rawtime = (time_t)ts / 1000;
        struct tm timeinfo;
        localtime_s(&timeinfo, &rawtime);
        std::unordered_map<std::string, TzdValue> m;
        m["year"] = TzdValue((double)(timeinfo.tm_year + 1900));
        m["month"] = TzdValue((double)(timeinfo.tm_mon + 1));
        m["day"] = TzdValue((double)timeinfo.tm_mday);
        m["hour"] = TzdValue((double)timeinfo.tm_hour);
        m["minute"] = TzdValue((double)timeinfo.tm_min);
        m["second"] = TzdValue((double)timeinfo.tm_sec);
        m["weekday"] = TzdValue((double)timeinfo.tm_wday);
        m["dayOfYear"] = TzdValue((double)timeinfo.tm_yday);
        return TzdValue(m); });

    reg("dateDiff", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue(0.0);
        double t1 = valToDouble(args[0]);
        double t2 = valToDouble(args[1]);
        return TzdValue(t2 - t1); });

    // ---- Base64 encoding/decoding ----
    static const char b64Table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    reg("base64Encode", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("");
        std::string input = args[0].sVal;
        std::string output;
        int val = 0, valb = -6;
        for (unsigned char c : input) {
            val = (val << 8) + c;
            valb += 8;
            while (valb >= 0) {
                output.push_back(b64Table[(val >> valb) & 0x3F]);
                valb -= 6;
            }
        }
        if (valb > 0) output.push_back(b64Table[(val << (6 - valb)) & 0x3F]);
        while (output.size() % 4) output.push_back('=');
        return TzdValue(output); });

    reg("base64Decode", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("");
        std::string input = args[0].sVal;
        static int b64DecTable[128] = {0};
        static bool initTable = false;
        if (!initTable) {
            for (int i = 0; i < 64; i++) b64DecTable[(int)b64Table[i]] = i + 1;
            initTable = true;
        }
        std::string output;
        int val = 0, valb = -8;
        for (unsigned char c : input) {
            if (c == '=') break;
            if ((int)c >= 128 || b64DecTable[c] == 0) continue;
            val = (val << 6) + b64DecTable[c] - 1;
            valb += 6;
            if (valb >= 0) {
                output.push_back((char)((val >> valb) & 0xFF));
                valb -= 8;
            }
        }
        return TzdValue(output); });

    // ---- CRC32 ----
    reg("crc32", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0.0);
        std::string data = args[0].sVal;
        static uint32_t table[256] = {0};
        static bool initTable = false;
        if (!initTable) {
            for (uint32_t i = 0; i < 256; i++) {
                uint32_t crc = i;
                for (int j = 0; j < 8; j++)
                    crc = (crc & 1) ? (0xEDB88320 ^ (crc >> 1)) : (crc >> 1);
                table[i] = crc;
            }
            initTable = true;
        }
        uint32_t crc = 0xFFFFFFFF;
        for (unsigned char c : data) {
            crc = table[(crc ^ c) & 0xFF] ^ (crc >> 8);
        }
        return TzdValue((double)(crc ^ 0xFFFFFFFF)); });

    // ---- Hash (simple FNV-1a 64-bit) ----
    reg("hash", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0.0);
        std::string data = args[0].sVal;
        uint64_t hash = 14695981039346656037ULL;
        for (unsigned char c : data) {
            hash ^= c;
            hash *= 1099511628211ULL;
        }
        return TzdValue((double)hash); });

    // ---- Environment variables ----
    reg("getEnv", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("");
        const char* val = std::getenv(args[0].sVal.c_str());
        return TzdValue(val ? std::string(val) : ""); });

    reg("setEnv", [](auto args) -> TzdValue
        {
            if (args.size() < 2)
                return TzdValue(false);
#ifdef _WIN32
            return TzdValue(_putenv_s(args[0].sVal.c_str(), args[1].sVal.c_str()) == 0);
#else
            return TzdValue(setenv(args[0].sVal.c_str(), args[1].sVal.c_str(), 1) == 0);
#endif
        });

    // ---- Additional math functions ----
    reg("cbrt", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0.0);
        return TzdValue(std::cbrt(valToDouble(args[0]))); });

    reg("log1p", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0.0);
        return TzdValue(std::log1p(valToDouble(args[0]))); });

    reg("expm1", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0.0);
        return TzdValue(std::expm1(valToDouble(args[0]))); });

    reg("comb", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue(0.0);
        long long n = (long long)valToDouble(args[0]);
        long long k = (long long)valToDouble(args[1]);
        if (k < 0 || k > n) return TzdValue(0.0);
        if (k > n - k) k = n - k;
        double result = 1.0;
        for (long long i = 0; i < k; i++) {
            result = result * (n - i) / (i + 1);
        }
        return TzdValue(result); });

    reg("perm", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue(0.0);
        long long n = (long long)valToDouble(args[0]);
        long long k = (long long)valToDouble(args[1]);
        if (k < 0 || k > n) return TzdValue(0.0);
        double result = 1.0;
        for (long long i = 0; i < k; i++) result *= (n - i);
        return TzdValue(result); });

    reg("fib", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0.0);
        long long n = (long long)valToDouble(args[0]);
        if (n <= 0) return TzdValue(0.0);
        if (n == 1) return TzdValue(1.0);
        double a = 0, b = 1;
        for (long long i = 2; i <= n; i++) {
            double c = a + b; a = b; b = c;
        }
        return TzdValue(b); });

    reg("isPowerOf2", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(false);
        long long n = (long long)valToDouble(args[0]);
        return TzdValue(n > 0 && (n & (n - 1)) == 0); });

    reg("nextPowerOf2", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(1.0);
        long long n = (long long)valToDouble(args[0]);
        if (n <= 1) return TzdValue(1.0);
        n--;
        n |= n >> 1; n |= n >> 2; n |= n >> 4; n |= n >> 8; n |= n >> 16; n |= n >> 32;
        return TzdValue((double)(n + 1)); });

    reg("isnan_t", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(false);
        return TzdValue(std::isnan(valToDouble(args[0]))); });

    reg("isinf_t", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(false);
        return TzdValue(std::isinf(valToDouble(args[0]))); });

    reg("isfinite_t", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(false);
        return TzdValue(std::isfinite(valToDouble(args[0]))); });

    // ---- Additional string functions ----
    reg("toTitleCase", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("");
        std::string s = args[0].sVal;
        bool newWord = true;
        for (char& c : s) {
            if (std::isspace((unsigned char)c)) { newWord = true; continue; }
            if (newWord) { c = (char)std::toupper((unsigned char)c); newWord = false; }
            else c = (char)std::tolower((unsigned char)c);
        }
        return TzdValue(s); });

    reg("levenshtein", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue(0.0);
        std::string s1 = args[0].sVal, s2 = args[1].sVal;
        int m = (int)s1.size(), n = (int)s2.size();
        std::vector<int> prev(n + 1), curr(n + 1);
        for (int j = 0; j <= n; j++) prev[j] = j;
        for (int i = 1; i <= m; i++) {
            curr[0] = i;
            for (int j = 1; j <= n; j++) {
                int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;
                curr[j] = (std::min)({prev[j] + 1, curr[j - 1] + 1, prev[j - 1] + cost});
            }
            prev = curr;
        }
        return TzdValue((double)prev[n]); });

    reg("countSubstr", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue(0.0);
        std::string str = args[0].sVal, sub = args[1].sVal;
        if (sub.empty()) return TzdValue(0.0);
        int count = 0;
        size_t pos = 0;
        while ((pos = str.find(sub, pos)) != std::string::npos) {
            count++; pos += sub.size();
        }
        return TzdValue((double)count); });

    reg("wordCount", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue(0.0);
        std::string s = args[0].sVal;
        int count = 0;
        bool inWord = false;
        for (char c : s) {
            if (std::isalpha((unsigned char)c)) {
                if (!inWord) { count++; inWord = true; }
            } else inWord = false;
        }
        return TzdValue((double)count); });

    reg("toCamelCase", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("");
        std::string s = args[0].sVal;
        std::string result;
        bool upperNext = false;
        for (char c : s) {
            if (c == '_' || c == '-' || c == ' ') { upperNext = true; continue; }
            result.push_back(upperNext ? (char)std::toupper((unsigned char)c) : c);
            upperNext = false;
        }
        return TzdValue(result); });

    reg("toSnakeCase", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("");
        std::string s = args[0].sVal;
        std::string result;
        for (size_t i = 0; i < s.size(); i++) {
            char c = s[i];
            if (std::isupper((unsigned char)c)) {
                if (!result.empty() && result.back() != '_') result.push_back('_');
                result.push_back((char)std::tolower((unsigned char)c));
            } else result.push_back(c);
        }
        return TzdValue(result); });

    reg("escape", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("");
        std::string s = args[0].sVal;
        std::string result;
        for (char c : s) {
            switch (c) {
            case '"': result += "\\\""; break;
            case '\\': result += "\\\\"; break;
            case '\n': result += "\\n"; break;
            case '\r': result += "\\r"; break;
            case '\t': result += "\\t"; break;
            default: result.push_back(c);
            }
        }
        return TzdValue(result); });

    reg("unescape", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue("");
        std::string s = args[0].sVal;
        std::string result;
        for (size_t i = 0; i < s.size(); i++) {
            if (s[i] == '\\' && i + 1 < s.size()) {
                switch (s[i + 1]) {
                case '"': result.push_back('"'); i++; break;
                case '\\': result.push_back('\\'); i++; break;
                case 'n': result.push_back('\n'); i++; break;
                case 'r': result.push_back('\r'); i++; break;
                case 't': result.push_back('\t'); i++; break;
                default: result.push_back(s[i]);
                }
            } else result.push_back(s[i]);
        }
        return TzdValue(result); });

    // ---- UUID generation ----
    reg("uuid", [](auto args) -> TzdValue
        {
        static std::mt19937_64 gen(std::random_device{}());
        std::uniform_int_distribution<uint64_t> dis;
        uint64_t a = dis(gen), b = dis(gen);
        a = (a & 0xFFFFFFFFFFFF0FFFULL) | 0x4000ULL; // version 4
        b = (b & 0x3FFFFFFFFFFFFFFFULL) | 0x8000000000000000ULL; // variant
        char buf[37];
        snprintf(buf, sizeof(buf), "%08x-%04x-%04x-%04x-%012llx",
            (uint32_t)(a >> 32), (uint16_t)((a >> 16) & 0xFFFF), (uint16_t)(a & 0xFFFF),
            (uint16_t)(b >> 48), (unsigned long long)(b & 0xFFFFFFFFFFFFULL));
        return TzdValue(std::string(buf)); });

    // ---- Performance measurement ----
    reg("measure", [](auto args) -> TzdValue
        {
        // Returns a closure-like value: call once to start, call again to get elapsed
        // Simplified: just returns current high-res clock
        auto now = std::chrono::high_resolution_clock::now();
        auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(now.time_since_epoch());
        return TzdValue((double)ns.count()); });

    // ---- Additional data structure: Set operations ----
    reg("setCreate", [](auto args) -> TzdValue
        {
        std::unordered_map<std::string, TzdValue> m;
        for (const auto& a : args) {
            m[TzdInterpreter::getAsString(a)] = a;
        }
        TzdValue v(m);
        return v; });

    reg("setContains", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return TzdValue(false);
        if (args[0].type != TzdValue::MAP) return TzdValue(false);
        return TzdValue(args[0].mapVal.count(TzdInterpreter::getAsString(args[1])) > 0); });

    reg("setAdd", [](auto args) -> TzdValue
        {
        if (args.size() < 2 || args[0].type != TzdValue::MAP) return args[0];
        // Note: TzdValue is copy-on-write, so we return a new map
        std::unordered_map<std::string, TzdValue> m = args[0].mapVal;
        m[TzdInterpreter::getAsString(args[1])] = args[1];
        return TzdValue(m); });

    reg("setRemove", [](auto args) -> TzdValue
        {
        if (args.size() < 2 || args[0].type != TzdValue::MAP) return args[0];
        std::unordered_map<std::string, TzdValue> m = args[0].mapVal;
        m.erase(TzdInterpreter::getAsString(args[1]));
        return TzdValue(m); });

    reg("setSize", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::MAP) return TzdValue(0.0);
        return TzdValue((double)args[0].mapVal.size()); });

    reg("setUnion", [](auto args) -> TzdValue
        {
        if (args.size() < 2 || args[0].type != TzdValue::MAP || args[1].type != TzdValue::MAP)
            return args.empty() ? TzdValue() : args[0];
        std::unordered_map<std::string, TzdValue> m = args[0].mapVal;
        for (const auto& [k, v] : args[1].mapVal) m[k] = v;
        return TzdValue(m); });

    reg("setIntersect", [](auto args) -> TzdValue
        {
        if (args.size() < 2 || args[0].type != TzdValue::MAP || args[1].type != TzdValue::MAP)
            return TzdValue(std::unordered_map<std::string, TzdValue>{});
        std::unordered_map<std::string, TzdValue> result;
        for (const auto& [k, v] : args[0].mapVal) {
            if (args[1].mapVal.count(k)) result[k] = v;
        }
        return TzdValue(result); });

    reg("setDifference", [](auto args) -> TzdValue
        {
        if (args.size() < 2 || args[0].type != TzdValue::MAP || args[1].type != TzdValue::MAP)
            return args.empty() ? TzdValue() : args[0];
        std::unordered_map<std::string, TzdValue> result;
        for (const auto& [k, v] : args[0].mapVal) {
            if (!args[1].mapVal.count(k)) result[k] = v;
        }
        return TzdValue(result); });

    // ---- Queue/Stack operations (using arrays) ----
    reg("queuePush", [](auto args) -> TzdValue
        {
        if (args.size() < 2 || args[0].type != TzdValue::ARRAY) return args.empty() ? TzdValue() : args[0];
        std::vector<TzdValue> arr = args[0].arrVal;
        arr.push_back(args[1]);
        return TzdValue(arr); });

    reg("queuePop", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::ARRAY || args[0].arrVal.empty())
            return TzdValue();
        return args[0].arrVal.front(); });

    reg("queuePopAll", [](auto args) -> TzdValue
        {
            if (args.empty() || args[0].type != TzdValue::ARRAY)
                return TzdValue(std::vector<TzdValue>{});
            return args[0]; // Return the array itself (FIFO order)
        });

    reg("stackPush", [](auto args) -> TzdValue
        {
        if (args.size() < 2 || args[0].type != TzdValue::ARRAY) return args.empty() ? TzdValue() : args[0];
        std::vector<TzdValue> arr = args[0].arrVal;
        arr.push_back(args[1]);
        return TzdValue(arr); });

    reg("stackPop", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::ARRAY || args[0].arrVal.empty())
            return TzdValue();
        return args[0].arrVal.back(); });

    // ---- Additional conversion ----
    reg("toJSON", [](auto args) -> TzdValue
        {
            // Alias for jsonStringify
            if (args.empty())
                return TzdValue("null");
            // Delegate to jsonStringify by calling it through the interpreter
            return TzdValue(); // Simplified - user should use jsonStringify directly
        });

    reg("fromJSON", [](auto args) -> TzdValue
        {
        // Alias for jsonParse
        return TzdValue(); });

    reg("deepCopy", [](auto args) -> TzdValue
        {
            if (args.empty())
                return TzdValue();
            return args[0]; // TzdValue copy constructor does deep copy
        });

    reg("shuffle", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::ARRAY) return args[0];
        std::vector<TzdValue> arr = args[0].arrVal;
        static std::mt19937_64 gen(std::random_device{}());
        std::shuffle(arr.begin(), arr.end(), gen);
        return TzdValue(arr); });

    reg("sample", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::ARRAY || args[0].arrVal.empty())
            return TzdValue();
        int count = (args.size() > 1) ? (int)valToDouble(args[1]) : 1;
        std::vector<TzdValue> arr = args[0].arrVal;
        static std::mt19937_64 gen(std::random_device{}());
        std::shuffle(arr.begin(), arr.end(), gen);
        count = (std::min)(count, (int)arr.size());
        std::vector<TzdValue> result(arr.begin(), arr.begin() + count);
        return TzdValue(result); });

    reg("argmax", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::ARRAY || args[0].arrVal.empty())
            return TzdValue(0.0);
        double maxVal = valToDouble(args[0].arrVal[0]);
        int maxIdx = 0;
        for (int i = 1; i < (int)args[0].arrVal.size(); i++) {
            double v = valToDouble(args[0].arrVal[i]);
            if (v > maxVal) { maxVal = v; maxIdx = i; }
        }
        return TzdValue((double)maxIdx); });

    reg("argmin", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::ARRAY || args[0].arrVal.empty())
            return TzdValue(0.0);
        double minVal = valToDouble(args[0].arrVal[0]);
        int minIdx = 0;
        for (int i = 1; i < (int)args[0].arrVal.size(); i++) {
            double v = valToDouble(args[0].arrVal[i]);
            if (v < minVal) { minVal = v; minIdx = i; }
        }
        return TzdValue((double)minIdx); });

    reg("cumsum", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::ARRAY) return TzdValue(std::vector<TzdValue>{});
        std::vector<TzdValue> result;
        double sum = 0;
        for (const auto& v : args[0].arrVal) {
            sum += valToDouble(v);
            result.push_back(TzdValue(sum));
        }
        return TzdValue(result); });

    reg("diff", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::ARRAY || args[0].arrVal.size() < 2)
            return TzdValue(std::vector<TzdValue>{});
        std::vector<TzdValue> result;
        for (size_t i = 1; i < args[0].arrVal.size(); i++) {
            result.push_back(TzdValue(valToDouble(args[0].arrVal[i]) - valToDouble(args[0].arrVal[i - 1])));
        }
        return TzdValue(result); });

    reg("linspace_arr", [](auto args) -> TzdValue
        {
        if (args.size() < 3) return TzdValue(std::vector<TzdValue>{});
        double start = valToDouble(args[0]);
        double end = valToDouble(args[1]);
        int n = (int)valToDouble(args[2]);
        if (n <= 0) return TzdValue(std::vector<TzdValue>{});
        std::vector<TzdValue> result;
        if (n == 1) { result.push_back(TzdValue(start)); return TzdValue(result); }
        double step = (end - start) / (n - 1);
        for (int i = 0; i < n; i++) result.push_back(TzdValue(start + i * step));
        return TzdValue(result); });

    // ---- OS info ----
    reg("getOsInfo", [](auto args) -> TzdValue
        {
        std::unordered_map<std::string, TzdValue> m;
#ifdef _WIN32
        m["os"] = TzdValue("Windows");
#else
        m["os"] = TzdValue("Linux/Unix");
#endif
        m["arch"] = TzdValue("x64");
        m["cores"] = TzdValue((double)std::thread::hardware_concurrency());
        return TzdValue(m); });

    // ---- Assertions and debugging ----
    reg("assert_t", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        bool cond = valToDouble(args[0]) != 0;
        if (!cond) {
            std::string msg = (args.size() > 1) ? args[1].sVal : "Assertion failed";
            throw std::runtime_error(msg);
        }
        return TzdValue(); });

    reg("warn", [](auto args) -> TzdValue
        {
        if (args.empty()) return TzdValue();
        std::cerr << "[WARNING] " << TzdInterpreter::getAsString(args[0]) << std::endl;
        return TzdValue(); });

    // ---- Math constants ----
    reg("TAU", [](auto args) -> TzdValue
        { return TzdValue(6.28318530717958647692); });
    reg("SQRT2", [](auto args) -> TzdValue
        { return TzdValue(1.41421356237309504880); });
    reg("GOLDEN_RATIO", [](auto args) -> TzdValue
        { return TzdValue(1.61803398874989484820); });
    reg("EPSILON", [](auto args) -> TzdValue
        { return TzdValue(std::numeric_limits<double>::epsilon()); });

    auto getMapKeys = [](auto args) -> TzdValue
    {
        if (args.empty() || args[0].type != TzdValue::MAP)
            return TzdValue(std::vector<TzdValue>{});
        std::vector<TzdValue> result;
        for (const auto &[k, v] : args[0].mapVal)
            result.push_back(TzdValue(k));
        return TzdValue(result);
    };
    reg("mapKeys", getMapKeys);
    reg("keys", getMapKeys);

    auto getMapValues = [](auto args) -> TzdValue
    {
        if (args.empty() || args[0].type != TzdValue::MAP)
            return TzdValue(std::vector<TzdValue>{});
        std::vector<TzdValue> result;
        for (const auto &[k, v] : args[0].mapVal)
            result.push_back(v);
        return TzdValue(result);
    };
    reg("mapValues", getMapValues);
    reg("values", getMapValues);

    reg("mapHas", [](auto args) -> TzdValue
        {
        if (args.size() < 2 || args[0].type != TzdValue::MAP) return TzdValue(false);
        return TzdValue(args[0].mapVal.count(args[1].sVal) > 0); });

    reg("mapGet", [](auto args) -> TzdValue
        {
        if (args.size() < 2 || args[0].type != TzdValue::MAP) return TzdValue();
        auto it = args[0].mapVal.find(args[1].sVal);
        if (it != args[0].mapVal.end()) return it->second;
        return (args.size() > 2) ? args[2] : TzdValue(); });

    reg("mapEntries", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::MAP) return TzdValue(std::vector<TzdValue>{});
        std::vector<TzdValue> result;
        for (const auto& [k, v] : args[0].mapVal) {
            std::vector<TzdValue> entry;
            entry.push_back(TzdValue(k));
            entry.push_back(v);
            result.push_back(TzdValue(entry));
        }
        return TzdValue(result); });

    reg("mapFromEntries", [](auto args) -> TzdValue
        {
        if (args.empty() || args[0].type != TzdValue::ARRAY) return TzdValue(std::unordered_map<std::string, TzdValue>{});
        std::unordered_map<std::string, TzdValue> result;
        for (const auto& entry : args[0].arrVal) {
            if (entry.type == TzdValue::ARRAY && entry.arrVal.size() >= 2) {
                result[TzdInterpreter::getAsString(entry.arrVal[0])] = entry.arrVal[1];
            }
        }
        return TzdValue(result); });

    reg("mapMerge", [](auto args) -> TzdValue
        {
        if (args.size() < 2) return args.empty() ? TzdValue() : args[0];
        std::unordered_map<std::string, TzdValue> result;
        if (args[0].type == TzdValue::MAP) for (const auto& [k, v] : args[0].mapVal) result[k] = v;
        if (args[1].type == TzdValue::MAP) for (const auto& [k, v] : args[1].mapVal) result[k] = v;
        return TzdValue(result); });

    reg("mapFilter", [interp](auto args) -> TzdValue
        {
        // mapFilter(map, predicateFunc) - filter map entries
        // predicate receives (key, value) and returns bool
        if (args.size() < 2 || args[0].type != TzdValue::MAP) return TzdValue(std::unordered_map<std::string, TzdValue>{});
        std::unordered_map<std::string, TzdValue> result;
        for (const auto& [k, v] : args[0].mapVal) {
            std::vector<TzdValue> predArgs = {TzdValue(k), v};
            if (TzdInterpreter::getAsDoubleInternal(interp->callFunction(args[1], predArgs)) != 0.0) {
                result[k] = v;
            }
        }
        return TzdValue(result); });

    reg("mapMap", [interp](auto args) -> TzdValue
        {
        // mapMap(map, transformFunc) - transform map values
        // transform receives (key, value) and returns new value
        if (args.size() < 2 || args[0].type != TzdValue::MAP) return TzdValue(std::unordered_map<std::string, TzdValue>{});
        std::unordered_map<std::string, TzdValue> result;
        for (const auto& [k, v] : args[0].mapVal) {
            std::vector<TzdValue> tArgs = {TzdValue(k), v};
            result[k] = interp->callFunction(args[1], tArgs);
        }
        return TzdValue(result); });
}

// =========================================================================
// 15. Hardware & Platform Metrics Native Module
// =========================================================================
#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#include <intrin.h>
#pragma comment(lib, "psapi.lib")
#endif

using NativeWrapper = TzdFFIAdapter::WrapperFunc;

void TzdNativeModule::regHardware(TzdInterpreter *interp)
{
    if (TzdClassDef* existing = TzdOopManager::getClass("Hardware")) {
        interp->setGlobalVariable("Hardware", TzdValue(existing));
        return;
    }

    TzdClassDef* hwCls = new TzdClassDef("Hardware");

    auto addStatic = [hwCls](const std::string& name, NativeWrapper wrapper) {
        ClassMethod m;
        m.name = name;
        m.isStatic = true;
        m.isNative = true;
        m.nativeWrapper = wrapper;
        hwCls->methods[name] = m;
    };

    addStatic("cpuCount", [](const std::vector<TzdValue>& args) -> TzdValue {
        (void)args;
        return TzdValue((double)std::thread::hardware_concurrency());
    });

    addStatic("physicalCores", [](const std::vector<TzdValue>& args) -> TzdValue {
        (void)args;
#ifdef _WIN32
        DWORD length = 0;
        GetLogicalProcessorInformation(nullptr, &length);
        if (length > 0) {
            std::vector<SYSTEM_LOGICAL_PROCESSOR_INFORMATION> buffer(length / sizeof(SYSTEM_LOGICAL_PROCESSOR_INFORMATION));
            if (GetLogicalProcessorInformation(buffer.data(), &length)) {
                uint32_t physical = 0;
                for (const auto& info : buffer) {
                    if (info.Relationship == RelationProcessorCore) physical++;
                }
                if (physical > 0) return TzdValue((double)physical);
            }
        }
#endif
        return TzdValue((double)std::thread::hardware_concurrency());
    });

    addStatic("cpuBrand", [](const std::vector<TzdValue>& args) -> TzdValue {
        (void)args;
#ifdef _WIN32
        int cpuInfo[4] = {0};
        __cpuid(cpuInfo, 0x80000000);
        unsigned int nExIds = cpuInfo[0];
        if (nExIds >= 0x80000004) {
            char brand[0x40] = {0};
            for (unsigned int i = 0x80000002; i <= 0x80000004; ++i) {
                __cpuid(cpuInfo, i);
                memcpy(brand + (i - 0x80000002) * 16, cpuInfo, sizeof(cpuInfo));
            }
            return TzdValue(std::string(brand));
        }
#endif
        return TzdValue(std::string("Generic x86_64"));
    });

    addStatic("hasAVX2", [](const std::vector<TzdValue>& args) -> TzdValue {
        (void)args;
#if defined(_MSC_VER) && (defined(_M_X64) || defined(_M_IX86))
        int cpuInfo[4] = {0};
        __cpuid(cpuInfo, 0);
        if (cpuInfo[0] >= 7) {
            __cpuidex(cpuInfo, 7, 0);
            return TzdValue((cpuInfo[1] & (1 << 5)) != 0);
        }
#endif
        return TzdValue(false);
    });

    addStatic("hasAVX512", [](const std::vector<TzdValue>& args) -> TzdValue {
        (void)args;
#if defined(_MSC_VER) && (defined(_M_X64) || defined(_M_IX86))
        int cpuInfo[4] = {0};
        __cpuid(cpuInfo, 0);
        if (cpuInfo[0] >= 7) {
            __cpuidex(cpuInfo, 7, 0);
            return TzdValue((cpuInfo[1] & (1 << 16)) != 0);
        }
#endif
        return TzdValue(false);
    });

    addStatic("hasFMA", [](const std::vector<TzdValue>& args) -> TzdValue {
        (void)args;
#if defined(_MSC_VER) && (defined(_M_X64) || defined(_M_IX86))
        int cpuInfo[4] = {0};
        __cpuid(cpuInfo, 0);
        if (cpuInfo[0] >= 1) {
            __cpuid(cpuInfo, 1);
            return TzdValue((cpuInfo[2] & (1 << 12)) != 0);
        }
#endif
        return TzdValue(false);
    });

    addStatic("totalMemory", [](const std::vector<TzdValue>& args) -> TzdValue {
        (void)args;
#ifdef _WIN32
        MEMORYSTATUSEX memStatus;
        memStatus.dwLength = sizeof(memStatus);
        if (GlobalMemoryStatusEx(&memStatus)) {
            return TzdValue((double)memStatus.ullTotalPhys);
        }
#endif
        return TzdValue(0.0);
    });

    addStatic("availableMemory", [](const std::vector<TzdValue>& args) -> TzdValue {
        (void)args;
#ifdef _WIN32
        MEMORYSTATUSEX memStatus;
        memStatus.dwLength = sizeof(memStatus);
        if (GlobalMemoryStatusEx(&memStatus)) {
            return TzdValue((double)memStatus.ullAvailPhys);
        }
#endif
        return TzdValue(0.0);
    });

    addStatic("processMemory", [](const std::vector<TzdValue>& args) -> TzdValue {
        (void)args;
#ifdef _WIN32
        PROCESS_MEMORY_COUNTERS pmc;
        if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) {
            return TzdValue((double)pmc.WorkingSetSize);
        }
#endif
        return TzdValue(0.0);
    });

    addStatic("getInfo", [](const std::vector<TzdValue>& args) -> TzdValue {
        (void)args;
        std::unordered_map<std::string, TzdValue> info;
        info["logicalCores"] = TzdValue((double)std::thread::hardware_concurrency());
#ifdef _WIN32
        int cpuInfo[4] = {0};
        __cpuid(cpuInfo, 0x80000000);
        unsigned int nExIds = cpuInfo[0];
        if (nExIds >= 0x80000004) {
            char brand[0x40] = {0};
            for (unsigned int i = 0x80000002; i <= 0x80000004; ++i) {
                __cpuid(cpuInfo, i);
                memcpy(brand + (i - 0x80000002) * 16, cpuInfo, sizeof(cpuInfo));
            }
            info["cpuBrand"] = TzdValue(std::string(brand));
        } else {
            info["cpuBrand"] = TzdValue(std::string("Generic x86_64"));
        }
        __cpuid(cpuInfo, 0);
        if (cpuInfo[0] >= 7) {
            __cpuidex(cpuInfo, 7, 0);
            info["hasAVX2"] = TzdValue((cpuInfo[1] & (1 << 5)) != 0);
            info["hasAVX512"] = TzdValue((cpuInfo[1] & (1 << 16)) != 0);
        }
        MEMORYSTATUSEX memStatus;
        memStatus.dwLength = sizeof(memStatus);
        if (GlobalMemoryStatusEx(&memStatus)) {
            info["totalMemory"] = TzdValue((double)memStatus.ullTotalPhys);
            info["availableMemory"] = TzdValue((double)memStatus.ullAvailPhys);
        }
        PROCESS_MEMORY_COUNTERS pmc;
        if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) {
            info["processMemory"] = TzdValue((double)pmc.WorkingSetSize);
        }
#endif
        return TzdValue(info);
    });

    TzdOopManager::registerClass(hwCls);
    interp->setGlobalVariable("Hardware", TzdValue(hwCls));
}

// =========================================================================
// 16. Benchmark & High-Precision Timing Native Module
// =========================================================================
void TzdNativeModule::regBenchmark(TzdInterpreter *interp)
{
    if (TzdClassDef* existing = TzdOopManager::getClass("Benchmark")) {
        interp->setGlobalVariable("Benchmark", TzdValue(existing));
        return;
    }

    TzdClassDef* bmCls = new TzdClassDef("Benchmark");

    auto addStatic = [bmCls](const std::string& name, NativeWrapper wrapper) {
        ClassMethod m;
        m.name = name;
        m.isStatic = true;
        m.isNative = true;
        m.nativeWrapper = wrapper;
        bmCls->methods[name] = m;
    };

    addStatic("nanoTime", [](const std::vector<TzdValue>& args) -> TzdValue {
        (void)args;
        auto now = std::chrono::high_resolution_clock::now();
        double ns = (double)std::chrono::duration_cast<std::chrono::nanoseconds>(now.time_since_epoch()).count();
        return TzdValue(ns);
    });

    addStatic("microTime", [](const std::vector<TzdValue>& args) -> TzdValue {
        (void)args;
        auto now = std::chrono::high_resolution_clock::now();
        double us = (double)std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch()).count();
        return TzdValue(us);
    });

    addStatic("measure", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.empty()) return TzdValue();
        auto start = std::chrono::high_resolution_clock::now();
        TzdValue ret;
        try {
            if (g_CurrentInterpreter) {
                ret = g_CurrentInterpreter->callFunction(args[0], {});
            }
        } catch (...) {}
        auto end = std::chrono::high_resolution_clock::now();
        double elapsedNs = (double)std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
        double elapsedMs = elapsedNs / 1000000.0;

        std::unordered_map<std::string, TzdValue> res;
        res["timeNs"] = TzdValue(elapsedNs);
        res["timeMs"] = TzdValue(elapsedMs);
        res["result"] = ret;
        return TzdValue(res);
    });

    TzdOopManager::registerClass(bmCls);
    interp->setGlobalVariable("Benchmark", TzdValue(bmCls));
}

// =========================================================================
// 17. Encoding & Checksum Native Module (Base64, Hex, CRC32, Adler32)
// =========================================================================
static const char s_b64chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

static std::string base64EncodeInternal(const std::string& in) {
    std::string out;
    int val = 0, valb = -6;
    for (uint8_t c : in) {
        val = (val << 8) + c;
        valb += 8;
        while (valb >= 0) {
            out.push_back(s_b64chars[(val >> valb) & 0x3F]);
            valb -= 6;
        }
    }
    if (valb > -6) out.push_back(s_b64chars[((val << 8) >> (valb + 8)) & 0x3F]);
    while (out.size() % 4) out.push_back('=');
    return out;
}

static std::string base64DecodeInternal(const std::string& in) {
    std::string out;
    std::vector<int> T(256, -1);
    for (int i = 0; i < 64; i++) T[(unsigned char)s_b64chars[i]] = i;
    int val = 0, valb = -8;
    for (uint8_t c : in) {
        if (T[c] == -1) break;
        val = (val << 6) + T[c];
        valb += 6;
        if (valb >= 0) {
            out.push_back(char((val >> valb) & 0xFF));
            valb -= 8;
        }
    }
    return out;
}

static std::string hexEncodeInternal(const std::string& in) {
    static const char hexDigits[] = "0123456789ABCDEF";
    std::string out;
    out.reserve(in.size() * 2);
    for (uint8_t b : in) {
        out.push_back(hexDigits[(b >> 4) & 0x0F]);
        out.push_back(hexDigits[b & 0x0F]);
    }
    return out;
}

static std::string hexDecodeInternal(const std::string& in) {
    std::string out;
    out.reserve(in.size() / 2);
    for (size_t i = 0; i + 1 < in.size(); i += 2) {
        auto hexVal = [](char c) -> int {
            if (c >= '0' && c <= '9') return c - '0';
            if (c >= 'a' && c <= 'f') return c - 'a' + 10;
            if (c >= 'A' && c <= 'F') return c - 'A' + 10;
            return 0;
        };
        uint8_t byte = (hexVal(in[i]) << 4) | hexVal(in[i + 1]);
        out.push_back((char)byte);
    }
    return out;
}

static uint32_t crc32Internal(const std::string& data) {
    uint32_t crc = 0xFFFFFFFF;
    for (uint8_t b : data) {
        crc ^= b;
        for (int k = 0; k < 8; ++k) {
            crc = (crc >> 1) ^ (0xEDB88320 & (-(int)(crc & 1)));
        }
    }
    return ~crc;
}

static uint32_t adler32Internal(const std::string& data) {
    uint32_t a = 1, b = 0;
    for (uint8_t c : data) {
        a = (a + c) % 65521;
        b = (b + a) % 65521;
    }
    return (b << 16) | a;
}

void TzdNativeModule::regEncoding(TzdInterpreter *interp)
{
    if (TzdClassDef* existing = TzdOopManager::getClass("Encoding")) {
        interp->setGlobalVariable("Encoding", TzdValue(existing));
        return;
    }

    TzdClassDef* encCls = new TzdClassDef("Encoding");

    auto addStatic = [encCls](const std::string& name, NativeWrapper wrapper) {
        ClassMethod m;
        m.name = name;
        m.isStatic = true;
        m.isNative = true;
        m.nativeWrapper = wrapper;
        encCls->methods[name] = m;
    };

    addStatic("base64Encode", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.empty()) return TzdValue(std::string(""));
        return TzdValue(base64EncodeInternal(args[0].sVal));
    });

    addStatic("base64Decode", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.empty()) return TzdValue(std::string(""));
        return TzdValue(base64DecodeInternal(args[0].sVal));
    });

    addStatic("hexEncode", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.empty()) return TzdValue(std::string(""));
        return TzdValue(hexEncodeInternal(args[0].sVal));
    });

    addStatic("hexDecode", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.empty()) return TzdValue(std::string(""));
        return TzdValue(hexDecodeInternal(args[0].sVal));
    });

    addStatic("crc32", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.empty()) return TzdValue(0.0);
        return TzdValue((double)crc32Internal(args[0].sVal));
    });

    addStatic("adler32", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.empty()) return TzdValue(0.0);
        return TzdValue((double)adler32Internal(args[0].sVal));
    });

    TzdOopManager::registerClass(encCls);
    interp->setGlobalVariable("Encoding", TzdValue(encCls));
}

// =========================================================================
// 18. ByteBuffer Native Buffer & Raw Memory Module
// =========================================================================
struct TzdRawBuffer {
    std::vector<uint8_t> bytes;
};

static std::unordered_map<TzdInstance*, TzdRawBuffer> s_rawBuffers;
static std::mutex s_rawBufferMutex;

void tzdOnRecycleByteBuffer(TzdInstance* inst) {
    std::lock_guard<std::mutex> lock(s_rawBufferMutex);
    s_rawBuffers.erase(inst);
}

static uint8_t* getByteBufferPtr(TzdInstance* inst, size_t* outCap = nullptr) {
    if (!inst || !inst->definition) return nullptr;
    int ptrIdx = inst->definition->getFieldIndex("_ptr");
    int capIdx = inst->definition->getFieldIndex("_cap");
    if (ptrIdx < 0) return nullptr;
    TzdValue ptrVal = inst->getMemberByIndex(ptrIdx);
    uint8_t* ptr = (uint8_t*)(uintptr_t)ptrVal.lVal;
    if (outCap && capIdx >= 0) {
        *outCap = (size_t)inst->getMemberByIndex(capIdx).lVal;
    }
    return ptr;
}

static void initByteBufferInstance(TzdClassDef* bbCls, TzdInstance* inst, size_t capacity) {
    if (!bbCls || !inst) return;
    std::lock_guard<std::mutex> lock(s_rawBufferMutex);
    auto& raw = s_rawBuffers[inst];
    raw.bytes.assign(capacity, 0);

    int ptrIdx = bbCls->getFieldIndex("_ptr");
    int capIdx = bbCls->getFieldIndex("_cap");
    int dirIdx = bbCls->getFieldIndex("_isDirect");

    if (ptrIdx >= 0) inst->setMemberByIndex(ptrIdx, TzdValue((long long)(uintptr_t)raw.bytes.data()));
    if (capIdx >= 0) inst->setMemberByIndex(capIdx, TzdValue((long long)capacity));
    if (dirIdx >= 0) {
        TzdValue bVal;
        bVal.type = TzdValue::BOOL;
        bVal.bVal = false;
        inst->setMemberByIndex(dirIdx, bVal);
    }
}

void TzdNativeModule::regByteBuffer(TzdInterpreter *interp)
{
    if (TzdClassDef* existing = TzdOopManager::getClass("ByteBuffer")) {
        interp->setGlobalVariable("ByteBuffer", TzdValue(existing));
        return;
    }

    TzdClassDef* bbCls = new TzdClassDef("ByteBuffer");

    // Fields
    ClassField fPtr;
    fPtr.name = "_ptr";
    fPtr.type = "long";
    bbCls->fields["_ptr"] = fPtr;

    ClassField fCap;
    fCap.name = "_cap";
    fCap.type = "long";
    bbCls->fields["_cap"] = fCap;

    ClassField fDir;
    fDir.name = "_isDirect";
    fDir.type = "bool";
    bbCls->fields["_isDirect"] = fDir;

    bbCls->rebuildFieldIndexMap();

    // Constructors
    ClassConstructor ctor1;
    ctor1.paramCount = 1;
    ctor1.params = { "capacity" };
    ctor1.isNative = true;
    ctor1.nativeWrapper = [bbCls](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.empty() || args[0].type != TzdValue::INSTANCE) return TzdValue();
        TzdInstance* inst = args[0].instanceVal;
        size_t cap = args.size() > 1 ? (size_t)args[1].lVal : 1024;
        initByteBufferInstance(bbCls, inst, cap);
        return TzdValue();
    };
    bbCls->constructors.push_back(ctor1);

    ClassConstructor ctor0;
    ctor0.paramCount = 0;
    ctor0.params = {};
    ctor0.isNative = true;
    ctor0.nativeWrapper = [bbCls](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.empty() || args[0].type != TzdValue::INSTANCE) return TzdValue();
        TzdInstance* inst = args[0].instanceVal;
        initByteBufferInstance(bbCls, inst, 1024);
        return TzdValue();
    };
    bbCls->constructors.push_back(ctor0);

    auto addMethod = [bbCls](const std::string& name, NativeWrapper wrapper) {
        ClassMethod m;
        m.name = name;
        m.isStatic = false;
        m.isNative = true;
        m.nativeWrapper = wrapper;
        bbCls->methods[name] = m;
    };

    auto addStatic = [bbCls](const std::string& name, NativeWrapper wrapper) {
        ClassMethod m;
        m.name = name;
        m.isStatic = true;
        m.isNative = true;
        m.nativeWrapper = wrapper;
        bbCls->methods[name] = m;
    };

    // Static Factory Methods
    addStatic("allocate", [bbCls](const std::vector<TzdValue>& args) -> TzdValue {
        size_t cap = !args.empty() ? (size_t)args[0].lVal : 1024;
        TzdInstance* inst = TzdInstance::create(bbCls);
        if (!inst) return TzdValue();
        inst->retain();
        initByteBufferInstance(bbCls, inst, cap);
        return TzdValue(inst);
    });

    addStatic("fromHex", [bbCls](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.empty()) return TzdValue();
        std::string hexStr = args[0].sVal;
        std::string raw = hexDecodeInternal(hexStr);
        TzdInstance* inst = TzdInstance::create(bbCls);
        if (!inst) return TzdValue();
        inst->retain();
        initByteBufferInstance(bbCls, inst, raw.size());
        size_t cap = 0;
        uint8_t* ptr = getByteBufferPtr(inst, &cap);
        if (ptr && !raw.empty()) {
            memcpy(ptr, raw.data(), raw.size());
        }
        return TzdValue(inst);
    });

    // Instance Methods
    addMethod("capacity", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.empty() || args[0].type != TzdValue::INSTANCE) return TzdValue(0LL);
        size_t cap = 0;
        getByteBufferPtr(args[0].instanceVal, &cap);
        return TzdValue((long long)cap);
    });

    addMethod("size", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.empty() || args[0].type != TzdValue::INSTANCE) return TzdValue(0LL);
        size_t cap = 0;
        getByteBufferPtr(args[0].instanceVal, &cap);
        return TzdValue((long long)cap);
    });

    addMethod("isDirect", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.empty() || args[0].type != TzdValue::INSTANCE) return TzdValue(false);
        TzdInstance* inst = args[0].instanceVal;
        int dirIdx = inst->definition ? inst->definition->getFieldIndex("_isDirect") : -1;
        if (dirIdx >= 0) return inst->getMemberByIndex(dirIdx);
        return TzdValue(false);
    });

    addMethod("address", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.empty() || args[0].type != TzdValue::INSTANCE) return TzdValue(0LL);
        size_t cap = 0;
        uint8_t* ptr = getByteBufferPtr(args[0].instanceVal, &cap);
        return TzdValue((long long)(uintptr_t)ptr);
    });

    addMethod("writeI8", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.size() < 3 || args[0].type != TzdValue::INSTANCE) return TzdValue(false);
        size_t cap = 0;
        uint8_t* ptr = getByteBufferPtr(args[0].instanceVal, &cap);
        size_t offset = (size_t)args[1].lVal;
        if (ptr && offset + 1 <= cap) {
            ptr[offset] = (uint8_t)args[2].lVal;
            return TzdValue(true);
        }
        return TzdValue(false);
    });

    addMethod("readI8", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.size() < 2 || args[0].type != TzdValue::INSTANCE) return TzdValue(0);
        size_t cap = 0;
        uint8_t* ptr = getByteBufferPtr(args[0].instanceVal, &cap);
        size_t offset = (size_t)args[1].lVal;
        if (ptr && offset + 1 <= cap) {
            return TzdValue((int)(int8_t)ptr[offset]);
        }
        return TzdValue(0);
    });

    addMethod("writeI16", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.size() < 3 || args[0].type != TzdValue::INSTANCE) return TzdValue(false);
        size_t cap = 0;
        uint8_t* ptr = getByteBufferPtr(args[0].instanceVal, &cap);
        size_t offset = (size_t)args[1].lVal;
        if (ptr && offset + 2 <= cap) {
            int16_t v = (int16_t)args[2].lVal;
            memcpy(ptr + offset, &v, 2);
            return TzdValue(true);
        }
        return TzdValue(false);
    });

    addMethod("readI16", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.size() < 2 || args[0].type != TzdValue::INSTANCE) return TzdValue(0);
        size_t cap = 0;
        uint8_t* ptr = getByteBufferPtr(args[0].instanceVal, &cap);
        size_t offset = (size_t)args[1].lVal;
        if (ptr && offset + 2 <= cap) {
            int16_t v = 0;
            memcpy(&v, ptr + offset, 2);
            return TzdValue((int)v);
        }
        return TzdValue(0);
    });

    addMethod("writeI32", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.size() < 3 || args[0].type != TzdValue::INSTANCE) return TzdValue(false);
        size_t cap = 0;
        uint8_t* ptr = getByteBufferPtr(args[0].instanceVal, &cap);
        size_t offset = (size_t)args[1].lVal;
        if (ptr && offset + 4 <= cap) {
            int32_t v = (int32_t)args[2].lVal;
            memcpy(ptr + offset, &v, 4);
            return TzdValue(true);
        }
        return TzdValue(false);
    });

    addMethod("readI32", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.size() < 2 || args[0].type != TzdValue::INSTANCE) return TzdValue(0);
        size_t cap = 0;
        uint8_t* ptr = getByteBufferPtr(args[0].instanceVal, &cap);
        size_t offset = (size_t)args[1].lVal;
        if (ptr && offset + 4 <= cap) {
            int32_t v = 0;
            memcpy(&v, ptr + offset, 4);
            return TzdValue((int)v);
        }
        return TzdValue(0);
    });

    addMethod("writeI64", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.size() < 3 || args[0].type != TzdValue::INSTANCE) return TzdValue(false);
        size_t cap = 0;
        uint8_t* ptr = getByteBufferPtr(args[0].instanceVal, &cap);
        size_t offset = (size_t)args[1].lVal;
        if (ptr && offset + 8 <= cap) {
            int64_t v = (int64_t)args[2].lVal;
            memcpy(ptr + offset, &v, 8);
            return TzdValue(true);
        }
        return TzdValue(false);
    });

    addMethod("readI64", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.size() < 2 || args[0].type != TzdValue::INSTANCE) return TzdValue(0LL);
        size_t cap = 0;
        uint8_t* ptr = getByteBufferPtr(args[0].instanceVal, &cap);
        size_t offset = (size_t)args[1].lVal;
        if (ptr && offset + 8 <= cap) {
            int64_t v = 0;
            memcpy(&v, ptr + offset, 8);
            return TzdValue((long long)v);
        }
        return TzdValue(0LL);
    });

    addMethod("writeF32", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.size() < 3 || args[0].type != TzdValue::INSTANCE) return TzdValue(false);
        size_t cap = 0;
        uint8_t* ptr = getByteBufferPtr(args[0].instanceVal, &cap);
        size_t offset = (size_t)args[1].lVal;
        if (ptr && offset + 4 <= cap) {
            float v = (float)args[2].dVal;
            memcpy(ptr + offset, &v, 4);
            return TzdValue(true);
        }
        return TzdValue(false);
    });

    addMethod("readF32", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.size() < 2 || args[0].type != TzdValue::INSTANCE) return TzdValue(0.0);
        size_t cap = 0;
        uint8_t* ptr = getByteBufferPtr(args[0].instanceVal, &cap);
        size_t offset = (size_t)args[1].lVal;
        if (ptr && offset + 4 <= cap) {
            float v = 0.0f;
            memcpy(&v, ptr + offset, 4);
            return TzdValue((double)v);
        }
        return TzdValue(0.0);
    });

    addMethod("writeF64", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.size() < 3 || args[0].type != TzdValue::INSTANCE) return TzdValue(false);
        size_t cap = 0;
        uint8_t* ptr = getByteBufferPtr(args[0].instanceVal, &cap);
        size_t offset = (size_t)args[1].lVal;
        if (ptr && offset + 8 <= cap) {
            double v = args[2].dVal;
            memcpy(ptr + offset, &v, 8);
            return TzdValue(true);
        }
        return TzdValue(false);
    });

    addMethod("readF64", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.size() < 2 || args[0].type != TzdValue::INSTANCE) return TzdValue(0.0);
        size_t cap = 0;
        uint8_t* ptr = getByteBufferPtr(args[0].instanceVal, &cap);
        size_t offset = (size_t)args[1].lVal;
        if (ptr && offset + 8 <= cap) {
            double v = 0.0;
            memcpy(&v, ptr + offset, 8);
            return TzdValue(v);
        }
        return TzdValue(0.0);
    });

    addMethod("writeString", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.size() < 3 || args[0].type != TzdValue::INSTANCE) return TzdValue(false);
        size_t cap = 0;
        uint8_t* ptr = getByteBufferPtr(args[0].instanceVal, &cap);
        size_t offset = (size_t)args[1].lVal;
        const std::string& s = args[2].sVal;
        if (ptr && offset + s.size() <= cap) {
            memcpy(ptr + offset, s.data(), s.size());
            return TzdValue(true);
        }
        return TzdValue(false);
    });

    addMethod("readString", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.size() < 3 || args[0].type != TzdValue::INSTANCE) return TzdValue(std::string(""));
        size_t cap = 0;
        uint8_t* ptr = getByteBufferPtr(args[0].instanceVal, &cap);
        size_t offset = (size_t)args[1].lVal;
        size_t len = (size_t)args[2].lVal;
        if (ptr && offset + len <= cap) {
            return TzdValue(std::string((char*)ptr + offset, len));
        }
        return TzdValue(std::string(""));
    });

    addMethod("fill", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.empty() || args[0].type != TzdValue::INSTANCE) return TzdValue(false);
        size_t cap = 0;
        uint8_t* ptr = getByteBufferPtr(args[0].instanceVal, &cap);
        uint8_t b = args.size() > 1 ? (uint8_t)args[1].lVal : 0;
        if (ptr && cap > 0) {
            memset(ptr, b, cap);
            return TzdValue(true);
        }
        return TzdValue(false);
    });

    addMethod("clear", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.empty() || args[0].type != TzdValue::INSTANCE) return TzdValue(false);
        size_t cap = 0;
        uint8_t* ptr = getByteBufferPtr(args[0].instanceVal, &cap);
        if (ptr && cap > 0) {
            memset(ptr, 0, cap);
            return TzdValue(true);
        }
        return TzdValue(false);
    });

    addMethod("toHex", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.empty() || args[0].type != TzdValue::INSTANCE) return TzdValue(std::string(""));
        size_t cap = 0;
        uint8_t* ptr = getByteBufferPtr(args[0].instanceVal, &cap);
        if (ptr && cap > 0) {
            return TzdValue(hexEncodeInternal(std::string((char*)ptr, cap)));
        }
        return TzdValue(std::string(""));
    });

    addMethod("dispose", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.empty() || args[0].type != TzdValue::INSTANCE) return TzdValue(false);
        tzdOnRecycleByteBuffer(args[0].instanceVal);
        return TzdValue(true);
    });

    TzdOopManager::registerClass(bbCls);
    interp->setGlobalVariable("ByteBuffer", TzdValue(bbCls));
}

// =========================================================================
// 19. GPU Context Native Module (`gpu.inject(name, value)`)
// =========================================================================
void TzdNativeModule::regGpu(TzdInterpreter* interp) {
    if (TzdClassDef* existing = TzdOopManager::getClass("gpu")) {
        interp->setGlobalVariable("gpu", TzdValue(existing));
        return;
    }

    TzdClassDef* gpuCls = new TzdClassDef("gpu");
    auto addStatic = [gpuCls](const std::string& mname, NativeWrapper fn) {
        ClassMethod m;
        m.name = mname;
        m.isStatic = true;
        m.isNative = true;
        m.nativeWrapper = fn;
        gpuCls->methods[mname] = m;
    };

    addStatic("inject", [](const std::vector<TzdValue>& args) -> TzdValue {
        tzd_policy::enforceFeature(tzd_policy::POLICY_GPU_INJECT, "gpu.inject 上下文注入");
        if (args.size() < 2) {
            throw std::runtime_error("gpu.inject(name, value) 需要 2 个参数");
        }
        std::string key = TzdInterpreter::getAsString(std::any(args[0]));
        tzd_gpu::TzdGpuJitManager::getInstance().injectObject(key, args[1]);
        return TzdValue(true);
    });

    TzdOopManager::registerClass(gpuCls);
    interp->setGlobalVariable("gpu", TzdValue(gpuCls));
}

// =========================================================================
// 20. CLI Progress Bar Standard Functions
// =========================================================================
void TzdNativeModule::regProgress(TzdInterpreter* interp) {
    interp->registerNativeFunction("progress_create", [](const std::vector<TzdValue>& args) -> TzdValue {
        size_t total = 100;
        if (!args.empty()) {
            long long t = TzdInterpreter::getAsInt64Internal(args[0]);
            total = (t > 0) ? static_cast<size_t>(t) : 0;
        }
        std::string title = (args.size() >= 2) ? TzdInterpreter::getAsString(std::any(args[1])) : "";
        size_t width = 32;
        if (args.size() >= 3) {
            long long w = TzdInterpreter::getAsInt64Internal(args[2]);
            if (w >= 8) width = static_cast<size_t>(w);
        }
        std::string theme = (args.size() >= 4) ? TzdInterpreter::getAsString(std::any(args[3])) : "cyan";
        return TzdValue(static_cast<long long>(tzd_progress::create(total, title, width, theme)));
    });

    interp->registerNativeFunction("progress_update", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.size() < 2) throw std::runtime_error("progress_update(id, current, label?) 需要至少 2 个参数");
        int64_t id = TzdInterpreter::getAsInt64Internal(args[0]);
        long long cur = TzdInterpreter::getAsInt64Internal(args[1]);
        std::string label = (args.size() >= 3) ? TzdInterpreter::getAsString(std::any(args[2])) : "";
        tzd_progress::update(id, cur > 0 ? static_cast<size_t>(cur) : 0, label);
        return TzdValue();
    });

    interp->registerNativeFunction("progress_tick", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.empty()) throw std::runtime_error("progress_tick(id, step?, label?) 需要至少 1 个参数");
        int64_t id = TzdInterpreter::getAsInt64Internal(args[0]);
        size_t step = 1;
        if (args.size() >= 2) {
            long long s = TzdInterpreter::getAsInt64Internal(args[1]);
            if (s > 0) step = static_cast<size_t>(s);
        }
        std::string label = (args.size() >= 3) ? TzdInterpreter::getAsString(std::any(args[2])) : "";
        tzd_progress::tick(id, step, label);
        return TzdValue();
    });

    interp->registerNativeFunction("progress_set_theme", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.size() < 2) throw std::runtime_error("progress_set_theme(id, theme) 需要 2 个参数");
        int64_t id = TzdInterpreter::getAsInt64Internal(args[0]);
        std::string theme = TzdInterpreter::getAsString(std::any(args[1]));
        tzd_progress::setTheme(id, theme);
        return TzdValue();
    });

    interp->registerNativeFunction("progress_finish", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.empty()) throw std::runtime_error("progress_finish(id, message?) 需要至少 1 个参数");
        int64_t id = TzdInterpreter::getAsInt64Internal(args[0]);
        std::string msg = (args.size() >= 2) ? TzdInterpreter::getAsString(std::any(args[1])) : "";
        tzd_progress::finish(id, msg);
        return TzdValue();
    });

    interp->registerNativeFunction("progress_fail", [](const std::vector<TzdValue>& args) -> TzdValue {
        if (args.empty()) throw std::runtime_error("progress_fail(id, message?) 需要至少 1 个参数");
        int64_t id = TzdInterpreter::getAsInt64Internal(args[0]);
        std::string msg = (args.size() >= 2) ? TzdInterpreter::getAsString(std::any(args[1])) : "";
        tzd_progress::fail(id, msg);
        return TzdValue();
    });
}
