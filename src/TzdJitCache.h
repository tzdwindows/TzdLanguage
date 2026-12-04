#pragma once

#include <cstdint>
#include <shared_mutex>
#include <string>
#include <utility>
#include <vector>

struct TzdCachedImport {
    std::string rawPath;
    std::string targetModule;
    bool useCache = false;
};

struct TzdCachedFunc {
    std::string name;
    std::string jitInternalName;
    std::vector<std::string> params;
    std::vector<std::string> paramTypes;
    std::string returnType;
    bool isVararg = false;
    int32_t line = 0;
    int32_t column = 0;
};

struct TzdCachedField {
    std::string name;
    std::string type;
    int32_t fieldIndex = -1;
    bool isStatic = false;
    bool isConst = false;
    bool isPrivate = false;
    bool isProtected = false;
    uint8_t defaultKind = 0; // 0=NONE, 1=INT, 2=DOUBLE, 3=BOOL, 4=STRING
    int64_t defaultInt = 0;
    double defaultDouble = 0.0;
    bool defaultBool = false;
    std::string defaultStr;
};

struct TzdCachedMethod {
    std::string name;
    std::string jitInternalName;
    std::vector<std::string> params;
    std::vector<std::string> paramTypes;
    std::string returnType;
    bool isStatic = false;
    bool isPrivate = false;
    bool isProtected = false;
    bool isAbstract = false;
    bool isVararg = false;
    int32_t line = 0;
    int32_t column = 0;
};

struct TzdCachedCtor {
    std::string jitSymbolName;
    std::vector<std::string> params;
    std::vector<std::string> paramTypes;
    bool isVararg = false;
    int32_t line = 0;
    int32_t column = 0;
};

struct TzdCachedClass {
    std::string fullName;
    std::string simpleName;
    std::string parentName;
    std::vector<TzdCachedField> fields;
    std::vector<TzdCachedCtor> constructors;
    std::vector<TzdCachedMethod> methods;
};

struct TzdCachedModuleMeta {
    bool canBypassAntlr = false;
    std::string moduleName;
    std::vector<TzdCachedImport> imports;
    std::vector<TzdCachedFunc> functions;
    std::vector<TzdCachedClass> classes;
};

struct TzdJitCacheEntry {
    uint64_t sourceHash = 0;
    int32_t optLevel = 2;
    bool jitDebug = false;
    std::string initSymbol;
    std::vector<std::pair<std::string, std::string>> symbols; // (internalSymbol, userName)
    std::vector<std::string> strings;
    std::vector<std::string> selectors;
    std::vector<uint8_t> objBytes;
    TzdCachedModuleMeta moduleMeta;
};

class TzdJitCache {
public:
    static TzdJitCache& getInstance();

    void setEnabled(bool enabled);
    bool isEnabled() const;

    void setDefaultStdlibCache(bool enabled);
    bool isDefaultStdlibCache() const;

    void setCacheDir(const std::string& dir);
    std::string getCacheDir() const;

    static uint64_t computeHash(const std::string& sourceCode, int optLevel, bool jitDebug);
    static bool isStdlibPath(const std::string& path);

    std::string getCacheFilePath(const std::string& moduleKey) const;

    bool tryLoad(const std::string& moduleKey,
                 const std::string& sourceCode,
                 int optLevel,
                 bool jitDebug,
                 TzdJitCacheEntry& outEntry) const;

    bool save(const std::string& moduleKey,
              const std::string& sourceCode,
              int optLevel,
              bool jitDebug,
              const std::string& initSymbol,
              const std::vector<std::pair<std::string, std::string>>& symbols,
              const std::vector<std::string>& strings,
              const std::vector<std::string>& selectors,
              const void* objData,
              size_t objSize,
              const TzdCachedModuleMeta* moduleMeta = nullptr) const;

    bool inspectFile(const std::string& cacheFilePath, TzdJitCacheEntry& outEntry) const;
    std::vector<std::string> listCacheFiles() const;
    bool clearCache() const;

private:
    TzdJitCache();
    void ensureDefaultCacheDirLocked() const;
    std::string getCacheFilePathLocked(const std::string& moduleKey) const;

    mutable std::shared_mutex m_mutex;
    bool m_enabled = true;
    bool m_defaultStdlibCache = true;
    mutable std::string m_cacheDir;
};
