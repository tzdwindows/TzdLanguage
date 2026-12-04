#ifndef TZD_POLICY_H
#define TZD_POLICY_H

#include <cstdint>
#include <string>
#include <unordered_set>
#include <stdexcept>

namespace tzd_policy {

enum PolicyFlag : uint64_t {
    POLICY_NATIVE_DECL  = 1ULL << 0,
    POLICY_GPU_INJECT   = 1ULL << 1,
    POLICY_GPU_JIT      = 1ULL << 2,
    POLICY_GPU_CALL_CPU = 1ULL << 3,
    POLICY_FFI          = 1ULL << 4,
    POLICY_FILE_IO      = 1ULL << 5,
    POLICY_PROCESS      = 1ULL << 6,
    POLICY_NETWORK      = 1ULL << 7,
    POLICY_THREADS      = 1ULL << 8,
    POLICY_TORCH        = 1ULL << 9,
    POLICY_IMPORT       = 1ULL << 10,
    POLICY_ALL          = 0xFFFFFFFFFFFFFFFFULL
};

struct ExecutionPolicy {
    bool active = false;
    uint64_t allowedFlags = POLICY_ALL;
    bool allowlistMode = false;
    std::unordered_set<std::string> allowedApis;
    std::unordered_set<std::string> blockedApis;

    void reset() {
        active = false;
        allowedFlags = POLICY_ALL;
        allowlistMode = false;
        allowedApis.clear();
        blockedApis.clear();
    }

    inline bool hasFeature(uint64_t flag) const {
        if (!active) return true;
        return (allowedFlags & flag) != 0;
    }

    inline bool isApiAllowed(const std::string& name) const {
        if (!active) return true;
        if (blockedApis.count(name)) return false;
        if (allowlistMode) return allowedApis.count(name) > 0;
        return true;
    }
};

// Thread-local active policy pointer & script execution depth.
// Host C/C++ tzd_* API calls run at scriptDepth == 0 (or bypass checks),
// so policies ONLY restrict calls/declarations inside running scripts,
// and when active == false there is zero map/string overhead.
inline thread_local ExecutionPolicy* g_tlsPolicy = nullptr;
inline thread_local int g_tlsScriptDepth = 0;

inline ExecutionPolicy& globalPolicy() {
    static ExecutionPolicy pol;
    return pol;
}

inline ExecutionPolicy* currentPolicy() {
    return g_tlsPolicy ? g_tlsPolicy : &globalPolicy();
}

struct ScriptExecGuard {
    bool active = true;
    ScriptExecGuard() { ++g_tlsScriptDepth; }
    ~ScriptExecGuard() { --g_tlsScriptDepth; }
};

struct PolicyContextGuard {
    ExecutionPolicy* prev;
    explicit PolicyContextGuard(ExecutionPolicy* p) : prev(g_tlsPolicy) {
        g_tlsPolicy = p;
    }
    ~PolicyContextGuard() {
        g_tlsPolicy = prev;
    }
};

inline void enforceFeature(uint64_t flag, const char* featureName) {
    if (g_tlsScriptDepth <= 0) return;
    ExecutionPolicy* pol = currentPolicy();
    if (!pol || !pol->active) return;
    if ((pol->allowedFlags & flag) == 0) {
        throw std::runtime_error(std::string("策略拒绝: 脚本禁止使用 ") + featureName);
    }
}

inline void enforceApiCall(const std::string& apiName) {
    if (g_tlsScriptDepth <= 0) return;
    ExecutionPolicy* pol = currentPolicy();
    if (!pol || !pol->active) return;

    if (pol->blockedApis.count(apiName)) {
        throw std::runtime_error("策略拒绝: 脚本禁止调用 API '" + apiName + "'");
    }
    if (pol->allowlistMode && !pol->allowedApis.count(apiName)) {
        throw std::runtime_error("策略拒绝: API '" + apiName + "' 不在允许白名单中");
    }

    // Category flag checks for sensitive built-ins
    if ((pol->allowedFlags & POLICY_FILE_IO) == 0) {
        if (apiName == "readFile" || apiName == "writeFile" || apiName == "appendFile" ||
            apiName == "deleteFile" || apiName == "copyFile" || apiName == "writeLines" ||
            apiName == "readLines" || apiName == "fileExists" || apiName == "dirExists") {
            throw std::runtime_error("策略拒绝: 脚本禁止文件系统 API '" + apiName + "'");
        }
    }
    if ((pol->allowedFlags & POLICY_PROCESS) == 0) {
        if (apiName == "system" || apiName == "exec" || apiName == "shell" || apiName == "exit") {
            throw std::runtime_error("策略拒绝: 脚本禁止进程/系统 API '" + apiName + "'");
        }
    }
    if ((pol->allowedFlags & POLICY_TORCH) == 0 && apiName.rfind("torch_", 0) == 0) {
        throw std::runtime_error("策略拒绝: 脚本禁止深度学习 API '" + apiName + "'");
    }
}

} // namespace tzd_policy

#endif // TZD_POLICY_H
