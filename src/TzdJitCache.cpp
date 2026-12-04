#include "TzdJitCache.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <mutex>
#include <thread>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <bcrypt.h>
#include <wincrypt.h>
#pragma comment(lib, "bcrypt.lib")
#pragma comment(lib, "crypt32.lib")
#endif

namespace fs = std::filesystem;

namespace {
constexpr uint32_t TZDJIT_MAGIC = 0x54494A54; // "TJIT"
constexpr uint32_t TZDJIT_VERSION = 4;          // v4: v3 HMAC-SHA256 + ANTLR4 bypass module metadata
constexpr size_t TZDJIT_HMAC_SIZE = 32;
std::atomic<uint64_t> g_tmpCounter{0};

#ifdef _WIN32
std::string getHmacKeyFilePath(const std::string& fallbackDir) {
    char* localAppData = nullptr;
    size_t len = 0;
    if (_dupenv_s(&localAppData, &len, "LOCALAPPDATA") == 0 && localAppData && localAppData[0] != '\0') {
        fs::path p = fs::path(localAppData) / "TzdLang" / "tzdjit.key.dpapi";
        free(localAppData);
        return p.string();
    }
    if (localAppData) free(localAppData);
    return (fs::path(fallbackDir.empty() ? "jit_cache" : fallbackDir) / ".tzdjit_key.dpapi").string();
}

bool dpapiProtect(const std::vector<uint8_t>& plain, std::vector<uint8_t>& cipher) {
    DATA_BLOB inBlob{static_cast<DWORD>(plain.size()), const_cast<BYTE*>(plain.data())};
    DATA_BLOB outBlob{};
    if (!CryptProtectData(&inBlob, L"TzdJitCacheKey", nullptr, nullptr, nullptr,
                          CRYPTPROTECT_UI_FORBIDDEN, &outBlob)) {
        return false;
    }
    cipher.assign(outBlob.pbData, outBlob.pbData + outBlob.cbData);
    LocalFree(outBlob.pbData);
    return true;
}

bool dpapiUnprotect(const std::vector<uint8_t>& cipher, std::vector<uint8_t>& plain) {
    DATA_BLOB inBlob{static_cast<DWORD>(cipher.size()), const_cast<BYTE*>(cipher.data())};
    DATA_BLOB outBlob{};
    if (!CryptUnprotectData(&inBlob, nullptr, nullptr, nullptr, nullptr,
                            CRYPTPROTECT_UI_FORBIDDEN, &outBlob)) {
        return false;
    }
    plain.assign(outBlob.pbData, outBlob.pbData + outBlob.cbData);
    SecureZeroMemory(outBlob.pbData, outBlob.cbData);
    LocalFree(outBlob.pbData);
    return true;
}

bool getHmacKey(const std::string& fallbackDir, std::array<uint8_t, TZDJIT_HMAC_SIZE>& outKey) {
    static std::mutex s_keyMutex;
    static bool s_hasKey = false;
    static std::array<uint8_t, TZDJIT_HMAC_SIZE> s_key{};

    std::lock_guard<std::mutex> lk(s_keyMutex);
    if (s_hasKey) {
        outKey = s_key;
        return true;
    }

    std::string keyPath = getHmacKeyFilePath(fallbackDir);
    std::error_code ec;
    if (fs::exists(keyPath, ec)) {
        std::ifstream ifs(keyPath, std::ios::binary | std::ios::ate);
        if (ifs.is_open()) {
            std::streamsize sz = ifs.tellg();
            if (sz > 0 && sz <= 65536) {
                ifs.seekg(0, std::ios::beg);
                std::vector<uint8_t> cipher(static_cast<size_t>(sz));
                if (ifs.read(reinterpret_cast<char*>(cipher.data()), sz)) {
                    std::vector<uint8_t> plain;
                    if (dpapiUnprotect(cipher, plain) && plain.size() == TZDJIT_HMAC_SIZE) {
                        std::memcpy(s_key.data(), plain.data(), TZDJIT_HMAC_SIZE);
                        SecureZeroMemory(plain.data(), plain.size());
                        s_hasKey = true;
                        outKey = s_key;
                        return true;
                    }
                    if (!plain.empty()) SecureZeroMemory(plain.data(), plain.size());
                }
            }
        }
    }

    // Generate a fresh CSPRNG 256-bit key and seal it with DPAPI
    std::vector<uint8_t> fresh(TZDJIT_HMAC_SIZE);
    if (BCryptGenRandom(nullptr, fresh.data(), static_cast<ULONG>(fresh.size()),
                        BCRYPT_USE_SYSTEM_PREFERRED_RNG) != 0) {
        return false;
    }

    std::vector<uint8_t> cipher;
    if (!dpapiProtect(fresh, cipher)) {
        SecureZeroMemory(fresh.data(), fresh.size());
        return false;
    }

    fs::create_directories(fs::path(keyPath).parent_path(), ec);
    std::string tmpKey = keyPath + ".tmp";
    {
        std::ofstream ofs(tmpKey, std::ios::binary | std::ios::trunc);
        if (!ofs.is_open()) {
            SecureZeroMemory(fresh.data(), fresh.size());
            return false;
        }
        ofs.write(reinterpret_cast<const char*>(cipher.data()), static_cast<std::streamsize>(cipher.size()));
        if (!ofs.good()) {
            SecureZeroMemory(fresh.data(), fresh.size());
            return false;
        }
    }
    fs::rename(tmpKey, keyPath, ec);
    if (ec) {
        fs::remove(keyPath, ec);
        ec.clear();
        fs::rename(tmpKey, keyPath, ec);
    }

    std::memcpy(s_key.data(), fresh.data(), TZDJIT_HMAC_SIZE);
    SecureZeroMemory(fresh.data(), fresh.size());
    s_hasKey = true;
    outKey = s_key;
    return true;
}

bool computeHmacSha256(const std::array<uint8_t, TZDJIT_HMAC_SIZE>& key,
                       const uint8_t* data,
                       size_t len,
                       std::array<uint8_t, TZDJIT_HMAC_SIZE>& outTag) {
    BCRYPT_ALG_HANDLE hAlg = nullptr;
    BCRYPT_HASH_HANDLE hHash = nullptr;
    if (BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_SHA256_ALGORITHM, nullptr, BCRYPT_ALG_HANDLE_HMAC_FLAG) != 0) {
        return false;
    }
    bool ok = false;
    if (BCryptCreateHash(hAlg, &hHash, nullptr, 0, const_cast<PUCHAR>(key.data()),
                         static_cast<ULONG>(key.size()), 0) == 0) {
        if (BCryptHashData(hHash, const_cast<PUCHAR>(data), static_cast<ULONG>(len), 0) == 0 &&
            BCryptFinishHash(hHash, outTag.data(), static_cast<ULONG>(outTag.size()), 0) == 0) {
            ok = true;
        }
        BCryptDestroyHash(hHash);
    }
    BCryptCloseAlgorithmProvider(hAlg, 0);
    return ok;
}

bool constantTimeEqual(const uint8_t* a, const uint8_t* b, size_t len) {
    volatile uint8_t diff = 0;
    for (size_t i = 0; i < len; ++i) {
        diff |= (a[i] ^ b[i]);
    }
    return diff == 0;
}
#endif

void appendBytes(std::vector<uint8_t>& buf, const void* data, size_t len) {
    const uint8_t* p = static_cast<const uint8_t*>(data);
    buf.insert(buf.end(), p, p + len);
}

template <typename T>
void appendPod(std::vector<uint8_t>& buf, const T& v) {
    appendBytes(buf, &v, sizeof(T));
}

bool appendString(std::vector<uint8_t>& buf, const std::string& s) {
    if (s.size() > 16 * 1024 * 1024) return false;
    uint32_t len = static_cast<uint32_t>(s.size());
    appendPod(buf, len);
    if (len > 0) appendBytes(buf, s.data(), len);
    return true;
}

template <typename T>
bool readPodFromBuf(const uint8_t* buf, size_t total, size_t& pos, T& v) {
    if (pos + sizeof(T) > total) return false;
    std::memcpy(&v, buf + pos, sizeof(T));
    pos += sizeof(T);
    return true;
}

bool readStringFromBuf(const uint8_t* buf, size_t total, size_t& pos, std::string& s) {
    uint32_t len = 0;
    if (!readPodFromBuf(buf, total, pos, len)) return false;
    if (len > 16 * 1024 * 1024 || pos + len > total) return false;
    s.assign(reinterpret_cast<const char*>(buf + pos), len);
    pos += len;
    return true;
}

bool appendStringVec(std::vector<uint8_t>& buf, const std::vector<std::string>& v) {
    uint32_t cnt = static_cast<uint32_t>(v.size());
    appendPod(buf, cnt);
    for (const auto& s : v) {
        if (!appendString(buf, s)) return false;
    }
    return true;
}

bool readStringVecFromBuf(const uint8_t* buf, size_t total, size_t& pos, std::vector<std::string>& v) {
    uint32_t cnt = 0;
    if (!readPodFromBuf(buf, total, pos, cnt) || cnt > 100000) return false;
    v.clear();
    v.reserve(cnt);
    for (uint32_t i = 0; i < cnt; ++i) {
        std::string s;
        if (!readStringFromBuf(buf, total, pos, s)) return false;
        v.push_back(std::move(s));
    }
    return true;
}

bool appendModuleMeta(std::vector<uint8_t>& buf, const TzdCachedModuleMeta& meta) {
    uint8_t bypass = meta.canBypassAntlr ? 1 : 0;
    appendPod(buf, bypass);
    if (!bypass) return true;
    if (!appendString(buf, meta.moduleName)) return false;

    appendPod(buf, static_cast<uint32_t>(meta.imports.size()));
    for (const auto& imp : meta.imports) {
        if (!appendString(buf, imp.rawPath) || !appendString(buf, imp.targetModule)) return false;
        appendPod(buf, static_cast<uint8_t>(imp.useCache ? 1 : 0));
    }

    appendPod(buf, static_cast<uint32_t>(meta.functions.size()));
    for (const auto& fn : meta.functions) {
        if (!appendString(buf, fn.name) || !appendString(buf, fn.jitInternalName) ||
            !appendStringVec(buf, fn.params) || !appendStringVec(buf, fn.paramTypes) ||
            !appendString(buf, fn.returnType)) {
            return false;
        }
        appendPod(buf, static_cast<uint8_t>(fn.isVararg ? 1 : 0));
        appendPod(buf, fn.line);
        appendPod(buf, fn.column);
    }

    appendPod(buf, static_cast<uint32_t>(meta.classes.size()));
    for (const auto& cls : meta.classes) {
        if (!appendString(buf, cls.fullName) || !appendString(buf, cls.simpleName) ||
            !appendString(buf, cls.parentName)) {
            return false;
        }
        appendPod(buf, static_cast<uint32_t>(cls.fields.size()));
        for (const auto& f : cls.fields) {
            if (!appendString(buf, f.name) || !appendString(buf, f.type)) return false;
            appendPod(buf, f.fieldIndex);
            appendPod(buf, static_cast<uint8_t>(f.isStatic ? 1 : 0));
            appendPod(buf, static_cast<uint8_t>(f.isConst ? 1 : 0));
            appendPod(buf, static_cast<uint8_t>(f.isPrivate ? 1 : 0));
            appendPod(buf, static_cast<uint8_t>(f.isProtected ? 1 : 0));
            appendPod(buf, f.defaultKind);
            appendPod(buf, f.defaultInt);
            appendPod(buf, f.defaultDouble);
            appendPod(buf, static_cast<uint8_t>(f.defaultBool ? 1 : 0));
            if (!appendString(buf, f.defaultStr)) return false;
        }
        appendPod(buf, static_cast<uint32_t>(cls.constructors.size()));
        for (const auto& ct : cls.constructors) {
            if (!appendString(buf, ct.jitSymbolName) || !appendStringVec(buf, ct.params) ||
                !appendStringVec(buf, ct.paramTypes)) {
                return false;
            }
            appendPod(buf, static_cast<uint8_t>(ct.isVararg ? 1 : 0));
            appendPod(buf, ct.line);
            appendPod(buf, ct.column);
        }
        appendPod(buf, static_cast<uint32_t>(cls.methods.size()));
        for (const auto& m : cls.methods) {
            if (!appendString(buf, m.name) || !appendString(buf, m.jitInternalName) ||
                !appendStringVec(buf, m.params) || !appendStringVec(buf, m.paramTypes) ||
                !appendString(buf, m.returnType)) {
                return false;
            }
            appendPod(buf, static_cast<uint8_t>(m.isStatic ? 1 : 0));
            appendPod(buf, static_cast<uint8_t>(m.isPrivate ? 1 : 0));
            appendPod(buf, static_cast<uint8_t>(m.isProtected ? 1 : 0));
            appendPod(buf, static_cast<uint8_t>(m.isAbstract ? 1 : 0));
            appendPod(buf, static_cast<uint8_t>(m.isVararg ? 1 : 0));
            appendPod(buf, m.line);
            appendPod(buf, m.column);
        }
    }
    return true;
}

bool readModuleMetaFromBuf(const uint8_t* buf, size_t total, size_t& pos, TzdCachedModuleMeta& meta) {
    uint8_t bypass = 0;
    if (!readPodFromBuf(buf, total, pos, bypass)) return false;
    meta.canBypassAntlr = (bypass != 0);
    meta.moduleName.clear();
    meta.imports.clear();
    meta.functions.clear();
    meta.classes.clear();
    if (!meta.canBypassAntlr) return true;
    if (!readStringFromBuf(buf, total, pos, meta.moduleName)) return false;

    uint32_t impCount = 0;
    if (!readPodFromBuf(buf, total, pos, impCount) || impCount > 10000) return false;
    meta.imports.resize(impCount);
    for (uint32_t i = 0; i < impCount; ++i) {
        uint8_t uc = 0;
        if (!readStringFromBuf(buf, total, pos, meta.imports[i].rawPath) ||
            !readStringFromBuf(buf, total, pos, meta.imports[i].targetModule) ||
            !readPodFromBuf(buf, total, pos, uc)) {
            return false;
        }
        meta.imports[i].useCache = (uc != 0);
    }

    uint32_t fnCount = 0;
    if (!readPodFromBuf(buf, total, pos, fnCount) || fnCount > 50000) return false;
    meta.functions.resize(fnCount);
    for (uint32_t i = 0; i < fnCount; ++i) {
        auto& fn = meta.functions[i];
        uint8_t va = 0;
        if (!readStringFromBuf(buf, total, pos, fn.name) ||
            !readStringFromBuf(buf, total, pos, fn.jitInternalName) ||
            !readStringVecFromBuf(buf, total, pos, fn.params) ||
            !readStringVecFromBuf(buf, total, pos, fn.paramTypes) ||
            !readStringFromBuf(buf, total, pos, fn.returnType) ||
            !readPodFromBuf(buf, total, pos, va) ||
            !readPodFromBuf(buf, total, pos, fn.line) ||
            !readPodFromBuf(buf, total, pos, fn.column)) {
            return false;
        }
        fn.isVararg = (va != 0);
    }

    uint32_t clsCount = 0;
    if (!readPodFromBuf(buf, total, pos, clsCount) || clsCount > 20000) return false;
    meta.classes.resize(clsCount);
    for (uint32_t i = 0; i < clsCount; ++i) {
        auto& cls = meta.classes[i];
        if (!readStringFromBuf(buf, total, pos, cls.fullName) ||
            !readStringFromBuf(buf, total, pos, cls.simpleName) ||
            !readStringFromBuf(buf, total, pos, cls.parentName)) {
            return false;
        }
        uint32_t fldCount = 0;
        if (!readPodFromBuf(buf, total, pos, fldCount) || fldCount > 10000) return false;
        cls.fields.resize(fldCount);
        for (uint32_t j = 0; j < fldCount; ++j) {
            auto& f = cls.fields[j];
            uint8_t st = 0, co = 0, pr = 0, po = 0, db = 0;
            if (!readStringFromBuf(buf, total, pos, f.name) ||
                !readStringFromBuf(buf, total, pos, f.type) ||
                !readPodFromBuf(buf, total, pos, f.fieldIndex) ||
                !readPodFromBuf(buf, total, pos, st) ||
                !readPodFromBuf(buf, total, pos, co) ||
                !readPodFromBuf(buf, total, pos, pr) ||
                !readPodFromBuf(buf, total, pos, po) ||
                !readPodFromBuf(buf, total, pos, f.defaultKind) ||
                !readPodFromBuf(buf, total, pos, f.defaultInt) ||
                !readPodFromBuf(buf, total, pos, f.defaultDouble) ||
                !readPodFromBuf(buf, total, pos, db) ||
                !readStringFromBuf(buf, total, pos, f.defaultStr)) {
                return false;
            }
            f.isStatic = (st != 0);
            f.isConst = (co != 0);
            f.isPrivate = (pr != 0);
            f.isProtected = (po != 0);
            f.defaultBool = (db != 0);
        }
        uint32_t ctCount = 0;
        if (!readPodFromBuf(buf, total, pos, ctCount) || ctCount > 1000) return false;
        cls.constructors.resize(ctCount);
        for (uint32_t j = 0; j < ctCount; ++j) {
            auto& ct = cls.constructors[j];
            uint8_t va = 0;
            if (!readStringFromBuf(buf, total, pos, ct.jitSymbolName) ||
                !readStringVecFromBuf(buf, total, pos, ct.params) ||
                !readStringVecFromBuf(buf, total, pos, ct.paramTypes) ||
                !readPodFromBuf(buf, total, pos, va) ||
                !readPodFromBuf(buf, total, pos, ct.line) ||
                !readPodFromBuf(buf, total, pos, ct.column)) {
                return false;
            }
            ct.isVararg = (va != 0);
        }
        uint32_t mCount = 0;
        if (!readPodFromBuf(buf, total, pos, mCount) || mCount > 20000) return false;
        cls.methods.resize(mCount);
        for (uint32_t j = 0; j < mCount; ++j) {
            auto& m = cls.methods[j];
            uint8_t st = 0, pr = 0, po = 0, ab = 0, va = 0;
            if (!readStringFromBuf(buf, total, pos, m.name) ||
                !readStringFromBuf(buf, total, pos, m.jitInternalName) ||
                !readStringVecFromBuf(buf, total, pos, m.params) ||
                !readStringVecFromBuf(buf, total, pos, m.paramTypes) ||
                !readStringFromBuf(buf, total, pos, m.returnType) ||
                !readPodFromBuf(buf, total, pos, st) ||
                !readPodFromBuf(buf, total, pos, pr) ||
                !readPodFromBuf(buf, total, pos, po) ||
                !readPodFromBuf(buf, total, pos, ab) ||
                !readPodFromBuf(buf, total, pos, va) ||
                !readPodFromBuf(buf, total, pos, m.line) ||
                !readPodFromBuf(buf, total, pos, m.column)) {
                return false;
            }
            m.isStatic = (st != 0);
            m.isPrivate = (pr != 0);
            m.isProtected = (po != 0);
            m.isAbstract = (ab != 0);
            m.isVararg = (va != 0);
        }
    }
    return true;
}

uint64_t fnv1a64(const void* data, size_t len, uint64_t seed = 14695981039346656037ULL) {
    const uint8_t* p = static_cast<const uint8_t*>(data);
    uint64_t h = seed;
    for (size_t i = 0; i < len; ++i) {
        h ^= p[i];
        h *= 1099511628211ULL;
    }
    return h;
}

template <typename T>
bool writePod(std::ofstream& ofs, const T& v) {
    ofs.write(reinterpret_cast<const char*>(&v), sizeof(T));
    return ofs.good();
}

template <typename T>
bool readPod(std::ifstream& ifs, T& v) {
    ifs.read(reinterpret_cast<char*>(&v), sizeof(T));
    return ifs.good();
}

bool writeString(std::ofstream& ofs, const std::string& s) {
    uint32_t len = static_cast<uint32_t>(s.size());
    if (!writePod(ofs, len)) return false;
    if (len > 0) ofs.write(s.data(), len);
    return ofs.good();
}

bool readString(std::ifstream& ifs, std::string& s) {
    uint32_t len = 0;
    if (!readPod(ifs, len)) return false;
    if (len > 16 * 1024 * 1024) return false;
    s.resize(len);
    if (len > 0) ifs.read(&s[0], len);
    return ifs.good();
}

bool readEntryFromStream(std::ifstream& ifs, const std::string& fallbackDir, TzdJitCacheEntry& outEntry, bool verifyMac) {
    ifs.seekg(0, std::ios::end);
    std::streamoff fileSizeOff = ifs.tellg();
    if (fileSizeOff < static_cast<std::streamoff>(sizeof(uint32_t) * 2 + TZDJIT_HMAC_SIZE) ||
        fileSizeOff > static_cast<std::streamoff>(256ULL * 1024 * 1024)) {
        return false;
    }
    ifs.seekg(0, std::ios::beg);
    std::vector<uint8_t> raw(static_cast<size_t>(fileSizeOff));
    if (!ifs.read(reinterpret_cast<char*>(raw.data()), fileSizeOff)) return false;

    const size_t payloadSize = raw.size() - TZDJIT_HMAC_SIZE;
    const uint8_t* fileTag = raw.data() + payloadSize;

#ifdef _WIN32
    if (verifyMac) {
        std::array<uint8_t, TZDJIT_HMAC_SIZE> key{};
        std::array<uint8_t, TZDJIT_HMAC_SIZE> expectedTag{};
        if (!getHmacKey(fallbackDir, key) ||
            !computeHmacSha256(key, raw.data(), payloadSize, expectedTag) ||
            !constantTimeEqual(fileTag, expectedTag.data(), TZDJIT_HMAC_SIZE)) {
            std::cerr << "[JIT Cache Security] HMAC verification failed (tampered or untrusted cache); ignoring cached binary.\n";
            return false;
        }
    }
#else
    (void)fallbackDir;
    (void)verifyMac;
    (void)fileTag;
#endif

    size_t pos = 0;
    uint32_t magic = 0, version = 0;
    if (!readPodFromBuf(raw.data(), payloadSize, pos, magic) ||
        !readPodFromBuf(raw.data(), payloadSize, pos, version)) {
        return false;
    }
    if (magic != TZDJIT_MAGIC || version != TZDJIT_VERSION) return false;

    uint64_t fileHash = 0;
    int32_t fileOpt = 0;
    uint8_t fileDbg = 0;
    if (!readPodFromBuf(raw.data(), payloadSize, pos, fileHash) ||
        !readPodFromBuf(raw.data(), payloadSize, pos, fileOpt) ||
        !readPodFromBuf(raw.data(), payloadSize, pos, fileDbg)) {
        return false;
    }
    if (!readStringFromBuf(raw.data(), payloadSize, pos, outEntry.initSymbol)) return false;

    uint32_t symCount = 0;
    if (!readPodFromBuf(raw.data(), payloadSize, pos, symCount) || symCount > 100000) return false;
    outEntry.symbols.clear();
    outEntry.symbols.reserve(symCount);
    for (uint32_t i = 0; i < symCount; ++i) {
        std::string sym, usr;
        if (!readStringFromBuf(raw.data(), payloadSize, pos, sym) ||
            !readStringFromBuf(raw.data(), payloadSize, pos, usr)) {
            return false;
        }
        outEntry.symbols.emplace_back(std::move(sym), std::move(usr));
    }

    uint32_t strCount = 0;
    if (!readPodFromBuf(raw.data(), payloadSize, pos, strCount) || strCount > 500000) return false;
    outEntry.strings.clear();
    outEntry.strings.reserve(strCount);
    for (uint32_t i = 0; i < strCount; ++i) {
        std::string s;
        if (!readStringFromBuf(raw.data(), payloadSize, pos, s)) return false;
        outEntry.strings.push_back(std::move(s));
    }

    uint32_t selCount = 0;
    if (!readPodFromBuf(raw.data(), payloadSize, pos, selCount) || selCount > 500000) return false;
    outEntry.selectors.clear();
    outEntry.selectors.reserve(selCount);
    for (uint32_t i = 0; i < selCount; ++i) {
        std::string s;
        if (!readStringFromBuf(raw.data(), payloadSize, pos, s)) return false;
        outEntry.selectors.push_back(std::move(s));
    }

    uint64_t objSize = 0;
    if (!readPodFromBuf(raw.data(), payloadSize, pos, objSize) ||
        objSize > 256ULL * 1024 * 1024 ||
        pos + static_cast<size_t>(objSize) > payloadSize) {
        return false;
    }
    outEntry.objBytes.assign(raw.data() + pos, raw.data() + pos + static_cast<size_t>(objSize));
    pos += static_cast<size_t>(objSize);

    if (!readModuleMetaFromBuf(raw.data(), payloadSize, pos, outEntry.moduleMeta) || pos != payloadSize) {
        return false;
    }
    if (objSize == 0 && !outEntry.moduleMeta.canBypassAntlr) {
        return false;
    }

    outEntry.sourceHash = fileHash;
    outEntry.optLevel = fileOpt;
    outEntry.jitDebug = (fileDbg != 0);
    return true;
}
} // namespace

TzdJitCache::TzdJitCache() = default;

TzdJitCache& TzdJitCache::getInstance() {
    static TzdJitCache instance;
    return instance;
}

void TzdJitCache::setEnabled(bool enabled) {
    std::unique_lock<std::shared_mutex> lock(m_mutex);
    m_enabled = enabled;
}

bool TzdJitCache::isEnabled() const {
    std::shared_lock<std::shared_mutex> lock(m_mutex);
    return m_enabled;
}

void TzdJitCache::setDefaultStdlibCache(bool enabled) {
    std::unique_lock<std::shared_mutex> lock(m_mutex);
    m_defaultStdlibCache = enabled;
}

bool TzdJitCache::isDefaultStdlibCache() const {
    std::shared_lock<std::shared_mutex> lock(m_mutex);
    return m_defaultStdlibCache;
}

void TzdJitCache::setCacheDir(const std::string& dir) {
    std::unique_lock<std::shared_mutex> lock(m_mutex);
    m_cacheDir = dir;
}

void TzdJitCache::ensureDefaultCacheDirLocked() const {
    if (!m_cacheDir.empty()) return;
#ifdef _WIN32
    char exePath[MAX_PATH] = {0};
    if (GetModuleFileNameA(nullptr, exePath, MAX_PATH) > 0) {
        fs::path p(exePath);
        m_cacheDir = (p.parent_path() / "jit_cache").string();
        return;
    }
#endif
    m_cacheDir = (fs::current_path() / "jit_cache").string();
}

std::string TzdJitCache::getCacheDir() const {
    std::unique_lock<std::shared_mutex> lock(m_mutex);
    ensureDefaultCacheDirLocked();
    return m_cacheDir;
}

uint64_t TzdJitCache::computeHash(const std::string& sourceCode, int optLevel, bool jitDebug) {
    uint64_t h = fnv1a64(sourceCode.data(), sourceCode.size());
    h = fnv1a64(&optLevel, sizeof(optLevel), h);
    uint8_t dbg = jitDebug ? 1 : 0;
    h = fnv1a64(&dbg, sizeof(dbg), h);
    return h;
}

bool TzdJitCache::isStdlibPath(const std::string& path) {
    if (path.empty()) return false;
    std::string norm = path;
    std::replace(norm.begin(), norm.end(), '\\', '/');
    std::transform(norm.begin(), norm.end(), norm.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return norm.find("/stdlib/") != std::string::npos || norm.rfind("stdlib/", 0) == 0 ||
           norm.find("/tzd_packages/") != std::string::npos || norm.rfind("tzd_packages/", 0) == 0;
}

std::string TzdJitCache::getCacheFilePathLocked(const std::string& moduleKey) const {
    ensureDefaultCacheDirLocked();
    std::string base = fs::path(moduleKey).stem().string();
    if (base.empty()) base = "module";
    for (char& c : base) {
        if (!std::isalnum(static_cast<unsigned char>(c)) && c != '_' && c != '-') {
            c = '_';
        }
    }
    uint64_t pathHash = fnv1a64(moduleKey.data(), moduleKey.size());
    char hexBuf[32];
    std::snprintf(hexBuf, sizeof(hexBuf), "%016llx", static_cast<unsigned long long>(pathHash));
    return (fs::path(m_cacheDir) / (base + "_" + hexBuf + ".tzdjit")).string();
}

std::string TzdJitCache::getCacheFilePath(const std::string& moduleKey) const {
    std::unique_lock<std::shared_mutex> lock(m_mutex);
    return getCacheFilePathLocked(moduleKey);
}

bool TzdJitCache::tryLoad(const std::string& moduleKey,
                          const std::string& sourceCode,
                          int optLevel,
                          bool jitDebug,
                          TzdJitCacheEntry& outEntry) const {
    std::string cacheDir;
    std::string cacheFile;
    {
        std::unique_lock<std::shared_mutex> lock(m_mutex);
        if (!m_enabled || moduleKey.empty()) return false;
        ensureDefaultCacheDirLocked();
        cacheDir = m_cacheDir;
        cacheFile = getCacheFilePathLocked(moduleKey);
    }

    std::error_code ec;
    if (!fs::exists(cacheFile, ec)) return false;

    std::ifstream ifs(cacheFile, std::ios::binary);
    if (!ifs.is_open()) return false;

    if (!readEntryFromStream(ifs, cacheDir, outEntry, true)) {
        // Delete tampered or obsolete cache file so next compile refreshes it cleanly
        ifs.close();
        fs::remove(cacheFile, ec);
        return false;
    }
    uint64_t expectedHash = computeHash(sourceCode, optLevel, jitDebug);
    return outEntry.sourceHash == expectedHash && outEntry.optLevel == optLevel && outEntry.jitDebug == jitDebug;
}

bool TzdJitCache::save(const std::string& moduleKey,
                       const std::string& sourceCode,
                       int optLevel,
                       bool jitDebug,
                       const std::string& initSymbol,
                       const std::vector<std::pair<std::string, std::string>>& symbols,
                       const std::vector<std::string>& strings,
                       const std::vector<std::string>& selectors,
                       const void* objData,
                       size_t objSize,
                       const TzdCachedModuleMeta* moduleMeta) const {
    const bool allowEmptyObj = (moduleMeta && moduleMeta->canBypassAntlr);
    if (moduleKey.empty() || (!allowEmptyObj && (!objData || objSize == 0))) return false;

    std::string cacheDir;
    std::string cacheFile;
    {
        std::unique_lock<std::shared_mutex> lock(m_mutex);
        if (!m_enabled) return false;
        ensureDefaultCacheDirLocked();
        cacheDir = m_cacheDir;
        cacheFile = getCacheFilePathLocked(moduleKey);
    }

    std::error_code ec;
    fs::create_directories(cacheDir, ec);
    if (ec) return false;

    std::vector<uint8_t> payload;
    payload.reserve(4096 + objSize);

    uint32_t magic = TZDJIT_MAGIC;
    uint32_t version = TZDJIT_VERSION;
    uint64_t hash = computeHash(sourceCode, optLevel, jitDebug);
    int32_t opt = optLevel;
    uint8_t dbg = jitDebug ? 1 : 0;

    appendPod(payload, magic);
    appendPod(payload, version);
    appendPod(payload, hash);
    appendPod(payload, opt);
    appendPod(payload, dbg);
    if (!appendString(payload, initSymbol)) return false;

    uint32_t symCount = static_cast<uint32_t>(symbols.size());
    appendPod(payload, symCount);
    for (const auto& kv : symbols) {
        if (!appendString(payload, kv.first) || !appendString(payload, kv.second)) return false;
    }

    uint32_t strCount = static_cast<uint32_t>(strings.size());
    appendPod(payload, strCount);
    for (const auto& s : strings) {
        if (!appendString(payload, s)) return false;
    }

    uint32_t selCount = static_cast<uint32_t>(selectors.size());
    appendPod(payload, selCount);
    for (const auto& s : selectors) {
        if (!appendString(payload, s)) return false;
    }

    uint64_t sz = static_cast<uint64_t>(objSize);
    appendPod(payload, sz);
    if (objSize > 0 && objData) {
        appendBytes(payload, objData, objSize);
    }

    TzdCachedModuleMeta emptyMeta;
    if (!appendModuleMeta(payload, moduleMeta ? *moduleMeta : emptyMeta)) return false;

    std::array<uint8_t, TZDJIT_HMAC_SIZE> tag{};
#ifdef _WIN32
    std::array<uint8_t, TZDJIT_HMAC_SIZE> key{};
    if (!getHmacKey(cacheDir, key) || !computeHmacSha256(key, payload.data(), payload.size(), tag)) {
        return false;
    }
#endif

    uint64_t seq = g_tmpCounter.fetch_add(1, std::memory_order_relaxed);
    std::string tmpFile = cacheFile + "." + std::to_string(seq) + ".tmp";
    {
        std::ofstream ofs(tmpFile, std::ios::binary | std::ios::trunc);
        if (!ofs.is_open()) return false;
        ofs.write(reinterpret_cast<const char*>(payload.data()), static_cast<std::streamsize>(payload.size()));
        ofs.write(reinterpret_cast<const char*>(tag.data()), static_cast<std::streamsize>(tag.size()));
        if (!ofs.good()) return false;
    }

    std::unique_lock<std::shared_mutex> lock(m_mutex);
    fs::rename(tmpFile, cacheFile, ec);
    if (ec) {
        fs::remove(cacheFile, ec);
        ec.clear();
        fs::rename(tmpFile, cacheFile, ec);
    }
    return !ec;
}

bool TzdJitCache::inspectFile(const std::string& cacheFilePath, TzdJitCacheEntry& outEntry) const {
    std::ifstream ifs(cacheFilePath, std::ios::binary);
    if (!ifs.is_open()) return false;
    return readEntryFromStream(ifs, getCacheDir(), outEntry, true);
}

std::vector<std::string> TzdJitCache::listCacheFiles() const {
    std::string cacheDir;
    {
        std::unique_lock<std::shared_mutex> lock(m_mutex);
        ensureDefaultCacheDirLocked();
        cacheDir = m_cacheDir;
    }
    std::vector<std::string> out;
    std::error_code ec;
    if (!fs::exists(cacheDir, ec)) return out;
    for (const auto& entry : fs::directory_iterator(cacheDir, ec)) {
        if (entry.path().extension() == ".tzdjit") {
            out.push_back(entry.path().string());
        }
    }
    std::sort(out.begin(), out.end());
    return out;
}

bool TzdJitCache::clearCache() const {
    std::unique_lock<std::shared_mutex> lock(m_mutex);
    ensureDefaultCacheDirLocked();
    std::error_code ec;
    if (!fs::exists(m_cacheDir, ec)) return true;
    for (const auto& entry : fs::directory_iterator(m_cacheDir, ec)) {
        if (entry.path().extension() == ".tzdjit") {
            fs::remove(entry.path(), ec);
        }
    }
    return !ec;
}
