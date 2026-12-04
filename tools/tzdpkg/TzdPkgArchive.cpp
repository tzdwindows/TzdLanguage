#include "TzdPkgArchive.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>

#include <zlib.h>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <bcrypt.h>
#pragma comment(lib, "bcrypt.lib")
#endif

namespace fs = std::filesystem;

namespace tzdpkg {

namespace {
constexpr uint32_t TZDPKG_MAGIC = 0x474B5054; // "TPKG"
constexpr uint32_t TZDPKG_VERSION = 1;

void appendBytes(std::vector<uint8_t>& buf, const void* p, size_t len) {
    const uint8_t* b = static_cast<const uint8_t*>(p);
    buf.insert(buf.end(), b, b + len);
}

template <typename T>
void appendPod(std::vector<uint8_t>& buf, const T& v) {
    appendBytes(buf, &v, sizeof(T));
}

void appendString(std::vector<uint8_t>& buf, const std::string& s) {
    uint32_t len = static_cast<uint32_t>(s.size());
    appendPod(buf, len);
    if (len > 0) appendBytes(buf, s.data(), len);
}

template <typename T>
bool readPod(const uint8_t* buf, size_t total, size_t& pos, T& v) {
    if (pos + sizeof(T) > total) return false;
    std::memcpy(&v, buf + pos, sizeof(T));
    pos += sizeof(T);
    return true;
}

bool readString(const uint8_t* buf, size_t total, size_t& pos, std::string& s) {
    uint32_t len = 0;
    if (!readPod(buf, total, pos, len)) return false;
    if (len > 64 * 1024 * 1024 || pos + len > total) return false;
    s.assign(reinterpret_cast<const char*>(buf + pos), len);
    pos += len;
    return true;
}

std::string jsonEscape(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 8);
    for (unsigned char c : s) {
        switch (c) {
        case '"': out += "\\\""; break;
        case '\\': out += "\\\\"; break;
        case '\n': out += "\\n"; break;
        case '\r': out += "\\r"; break;
        case '\t': out += "\\t"; break;
        default: out += static_cast<char>(c); break;
        }
    }
    return out;
}

void skipWs(const std::string& s, size_t& i) {
    while (i < s.size() && std::isspace(static_cast<unsigned char>(s[i]))) ++i;
}

bool parseJsonString(const std::string& s, size_t& i, std::string& out) {
    skipWs(s, i);
    if (i >= s.size() || s[i] != '"') return false;
    ++i;
    out.clear();
    while (i < s.size()) {
        char c = s[i++];
        if (c == '"') return true;
        if (c == '\\' && i < s.size()) {
            char e = s[i++];
            switch (e) {
            case '"': out += '"'; break;
            case '\\': out += '\\'; break;
            case '/': out += '/'; break;
            case 'n': out += '\n'; break;
            case 'r': out += '\r'; break;
            case 't': out += '\t'; break;
            default: out += e; break;
            }
        } else {
            out += c;
        }
    }
    return false;
}

bool parseJsonStringArray(const std::string& s, size_t& i, std::vector<std::string>& out) {
    skipWs(s, i);
    if (i >= s.size() || s[i] != '[') return false;
    ++i;
    out.clear();
    skipWs(s, i);
    if (i < s.size() && s[i] == ']') {
        ++i;
        return true;
    }
    while (i < s.size()) {
        std::string item;
        if (!parseJsonString(s, i, item)) return false;
        out.push_back(std::move(item));
        skipWs(s, i);
        if (i < s.size() && s[i] == ',') {
            ++i;
            continue;
        }
        if (i < s.size() && s[i] == ']') {
            ++i;
            return true;
        }
        return false;
    }
    return false;
}

bool isSafeRelativePath(const std::string& rel) {
    if (rel.empty()) return false;
    if (rel.find(':') != std::string::npos) return false;
    if (rel.front() == '/' || rel.front() == '\\') return false;
    fs::path p(rel);
    for (const auto& part : p) {
        if (part == "..") return false;
    }
    return true;
}

bool isIgnoredRelPath(const std::string& rel) {
    std::string low = rel;
    std::transform(low.begin(), low.end(), low.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    if (low.rfind(".git/", 0) == 0 || low.rfind("jit_cache/", 0) == 0 ||
        low.rfind("tzd_packages/", 0) == 0 || low.rfind("build/", 0) == 0) {
        return true;
    }
    if (low.size() >= 7 && low.substr(low.size() - 7) == ".tzdpkg") return true;
    if (low == "tzdpkg.json") return true;
    return false;
}

EntryKind classifyEntry(const fs::path& p) {
    std::string ext = p.extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    if (ext == ".dll" || ext == ".so" || ext == ".dylib") return EntryKind::NativeDll;
    if (ext == ".tzd") return EntryKind::TzdScript;
    return EntryKind::Asset;
}
} // namespace

bool computeSha256Hex(const uint8_t* data, size_t len, std::string& outHex) {
#ifdef _WIN32
    BCRYPT_ALG_HANDLE hAlg = nullptr;
    BCRYPT_HASH_HANDLE hHash = nullptr;
    if (BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_SHA256_ALGORITHM, nullptr, 0) != 0) return false;
    std::array<uint8_t, 32> digest{};
    bool ok = false;
    if (BCryptCreateHash(hAlg, &hHash, nullptr, 0, nullptr, 0, 0) == 0) {
        if (BCryptHashData(hHash, const_cast<PUCHAR>(data), static_cast<ULONG>(len), 0) == 0 &&
            BCryptFinishHash(hHash, digest.data(), static_cast<ULONG>(digest.size()), 0) == 0) {
            ok = true;
        }
        BCryptDestroyHash(hHash);
    }
    BCryptCloseAlgorithmProvider(hAlg, 0);
    if (!ok) return false;
    std::ostringstream oss;
    oss << std::hex << std::setfill('0');
    for (uint8_t b : digest) oss << std::setw(2) << static_cast<int>(b);
    outHex = oss.str();
    return true;
#else
    (void)data; (void)len;
    outHex = "00000000";
    return true;
#endif
}

bool parseManifestJson(const std::string& jsonText, PackageManifest& outManifest, std::string& outErr) {
    size_t i = 0;
    skipWs(jsonText, i);
    if (i >= jsonText.size() || jsonText[i] != '{') {
        outErr = "tzdpkg.json 格式错误: 顶层必须是 JSON 对象";
        return false;
    }
    ++i;
    outManifest = PackageManifest{};
    while (i < jsonText.size()) {
        skipWs(jsonText, i);
        if (i < jsonText.size() && jsonText[i] == '}') {
            ++i;
            break;
        }
        std::string key;
        if (!parseJsonString(jsonText, i, key)) {
            outErr = "tzdpkg.json 解析键名失败";
            return false;
        }
        skipWs(jsonText, i);
        if (i >= jsonText.size() || jsonText[i] != ':') {
            outErr = "tzdpkg.json 缺少 ':'";
            return false;
        }
        ++i;
        skipWs(jsonText, i);
        if (i < jsonText.size() && jsonText[i] == '{') {
            if (key == "native") {
                ++i;
                while (i < jsonText.size()) {
                    skipWs(jsonText, i);
                    if (i < jsonText.size() && jsonText[i] == '}') { ++i; break; }
                    std::string pKey;
                    if (!parseJsonString(jsonText, i, pKey)) { outErr = "tzdpkg.json native 对象键名解析失败"; return false; }
                    skipWs(jsonText, i);
                    if (i >= jsonText.size() || jsonText[i] != ':') { outErr = "tzdpkg.json native 缺少 ':'"; return false; }
                    ++i;
                    std::vector<std::string> pArr;
                    if (!parseJsonStringArray(jsonText, i, pArr)) { outErr = "tzdpkg.json native 数组解析失败: " + pKey; return false; }
                    if (pKey == "windows" || pKey == "win") outManifest.nativeWin = std::move(pArr);
                    else if (pKey == "linux") outManifest.nativeLinux = std::move(pArr);
                    else if (pKey == "macos" || pKey == "darwin") outManifest.nativeMacos = std::move(pArr);
                    skipWs(jsonText, i);
                    if (i < jsonText.size() && jsonText[i] == ',') { ++i; continue; }
                    if (i < jsonText.size() && jsonText[i] == '}') { ++i; break; }
                }
            } else {
                outErr = "tzdpkg.json 不支持嵌套对象: " + key;
                return false;
            }
        } else if (i < jsonText.size() && jsonText[i] == '[') {
            std::vector<std::string> arr;
            if (!parseJsonStringArray(jsonText, i, arr)) {
                outErr = "tzdpkg.json 数组解析失败: " + key;
                return false;
            }
            if (key == "native_dlls") outManifest.nativeDlls = std::move(arr);
            else if (key == "native_win") outManifest.nativeWin = std::move(arr);
            else if (key == "native_linux") outManifest.nativeLinux = std::move(arr);
            else if (key == "native_macos") outManifest.nativeMacos = std::move(arr);
            else if (key == "cache_targets") outManifest.cacheTargets = std::move(arr);
        } else {
            std::string val;
            if (!parseJsonString(jsonText, i, val)) {
                outErr = "tzdpkg.json 字符串值解析失败: " + key;
                return false;
            }
            if (key == "name") outManifest.name = val;
            else if (key == "version") outManifest.version = val;
            else if (key == "description") outManifest.description = val;
            else if (key == "author") outManifest.author = val;
            else if (key == "entry") outManifest.entry = val;
        }
        skipWs(jsonText, i);
        if (i < jsonText.size() && jsonText[i] == ',') {
            ++i;
            continue;
        }
        if (i < jsonText.size() && jsonText[i] == '}') {
            ++i;
            break;
        }
    }
    if (outManifest.name.empty()) {
        outErr = "tzdpkg.json 缺少必填字段 'name'";
        return false;
    }
    for (char c : outManifest.name) {
        if (!std::isalnum(static_cast<unsigned char>(c)) && c != '_' && c != '-') {
            outErr = "包名只能包含字母、数字、'_' 或 '-'";
            return false;
        }
    }
    return true;
}

std::string serializeManifestJson(const PackageManifest& m) {
    std::ostringstream oss;
    oss << "{\n"
        << "  \"name\": \"" << jsonEscape(m.name) << "\",\n"
        << "  \"version\": \"" << jsonEscape(m.version) << "\",\n"
        << "  \"description\": \"" << jsonEscape(m.description) << "\",\n"
        << "  \"author\": \"" << jsonEscape(m.author) << "\",\n"
        << "  \"entry\": \"" << jsonEscape(m.entry) << "\",\n"
        << "  \"native_dlls\": [";
    for (size_t i = 0; i < m.nativeDlls.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << "\"" << jsonEscape(m.nativeDlls[i]) << "\"";
    }
    oss << "],\n  \"native\": {\n"
        << "    \"windows\": [";
    for (size_t i = 0; i < m.nativeWin.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << "\"" << jsonEscape(m.nativeWin[i]) << "\"";
    }
    oss << "],\n    \"linux\": [";
    for (size_t i = 0; i < m.nativeLinux.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << "\"" << jsonEscape(m.nativeLinux[i]) << "\"";
    }
    oss << "],\n    \"macos\": [";
    for (size_t i = 0; i < m.nativeMacos.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << "\"" << jsonEscape(m.nativeMacos[i]) << "\"";
    }
    oss << "]\n  },\n  \"cache_targets\": [";
    for (size_t i = 0; i < m.cacheTargets.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << "\"" << jsonEscape(m.cacheTargets[i]) << "\"";
    }
    oss << "]\n}\n";
    return oss.str();
}

bool packDirectoryToArchive(const std::string& projectDir,
                            const std::string& outArchivePath,
                            PackageArchive& outInfo,
                            std::string& outErr,
                            void (*onProgress)(size_t, size_t, const std::string&)) {
    std::error_code ec;
    fs::path root = fs::weakly_canonical(fs::path(projectDir), ec);
    if (ec || !fs::exists(root, ec) || !fs::is_directory(root, ec)) {
        outErr = "找不到包项目目录: " + projectDir;
        return false;
    }

    fs::path manifestPath = root / "tzdpkg.json";
    if (!fs::exists(manifestPath, ec)) {
        outErr = "目录中缺少 tzdpkg.json: " + manifestPath.string();
        return false;
    }
    {
        std::ifstream mfs(manifestPath);
        if (!mfs.is_open()) {
            outErr = "无法读取 tzdpkg.json";
            return false;
        }
        std::stringstream ss;
        ss << mfs.rdbuf();
        outInfo.manifestJson = ss.str();
    }
    if (!parseManifestJson(outInfo.manifestJson, outInfo.manifest, outErr)) {
        return false;
    }

    std::vector<fs::path> rawFiles;
    for (auto it = fs::recursive_directory_iterator(root, ec);
         !ec && it != fs::recursive_directory_iterator(); ++it) {
        if (!it->is_regular_file(ec)) continue;
        std::string rel = fs::relative(it->path(), root, ec).generic_string();
        if (rel.empty() || isIgnoredRelPath(rel)) continue;
        rawFiles.push_back(it->path());
    }
    std::sort(rawFiles.begin(), rawFiles.end());

    outInfo.entries.clear();
    std::vector<uint8_t> payload;
    appendString(payload, outInfo.manifestJson);
    appendPod(payload, static_cast<uint32_t>(rawFiles.size()));

    for (size_t idx = 0; idx < rawFiles.size(); ++idx) {
        std::string rel = fs::relative(rawFiles[idx], root, ec).generic_string();
        if (onProgress) onProgress(idx + 1, rawFiles.size(), rel);

        std::ifstream ifs(rawFiles[idx], std::ios::binary | std::ios::ate);
        if (!ifs.is_open()) {
            outErr = "无法读取文件: " + rel;
            return false;
        }
        std::streamoff sz = ifs.tellg();
        if (sz < 0) sz = 0;
        ifs.seekg(0, std::ios::beg);
        std::vector<uint8_t> raw(static_cast<size_t>(sz));
        if (sz > 0 && !ifs.read(reinterpret_cast<char*>(raw.data()), sz)) {
            outErr = "读取文件失败: " + rel;
            return false;
        }

        EntryKind kind = classifyEntry(rawFiles[idx]);
        uLongf compBound = compressBound(static_cast<uLong>(raw.size()));
        std::vector<uint8_t> comp(compBound);
        uLongf compSize = compBound;
        if (raw.empty()) {
            compSize = 0;
        } else if (compress2(comp.data(), &compSize, raw.data(), static_cast<uLong>(raw.size()), Z_BEST_COMPRESSION) != Z_OK) {
            outErr = "zlib 压缩失败: " + rel;
            return false;
        }

        appendString(payload, rel);
        appendPod(payload, static_cast<uint8_t>(kind));
        appendPod(payload, static_cast<uint64_t>(raw.size()));
        appendPod(payload, static_cast<uint64_t>(compSize));
        if (compSize > 0) appendBytes(payload, comp.data(), compSize);

        ArchiveEntry ae;
        ae.relativePath = rel;
        ae.kind = kind;
        ae.rawSize = static_cast<uint64_t>(raw.size());
        outInfo.entries.push_back(std::move(ae));
    }

    if (!computeSha256Hex(payload.data(), payload.size(), outInfo.sha256Hex)) {
        outErr = "计算 SHA-256 校验和失败";
        return false;
    }

    fs::path outPath(outArchivePath);
    if (outPath.has_parent_path()) fs::create_directories(outPath.parent_path(), ec);
    std::ofstream ofs(outPath, std::ios::binary | std::ios::trunc);
    if (!ofs.is_open()) {
        outErr = "无法写入包文件: " + outArchivePath;
        return false;
    }
    appendPod(payload, static_cast<uint32_t>(0)); // placeholder removed below
    // Header: [magic:4][version:4][sha256Hex len+bytes][payload]
    std::vector<uint8_t> header;
    appendPod(header, TZDPKG_MAGIC);
    appendPod(header, TZDPKG_VERSION);
    appendString(header, outInfo.sha256Hex);
    ofs.write(reinterpret_cast<const char*>(header.data()), static_cast<std::streamsize>(header.size()));
    ofs.write(reinterpret_cast<const char*>(payload.data()), static_cast<std::streamsize>(payload.size() - sizeof(uint32_t)));
    if (!ofs.good()) {
        outErr = "写入包文件失败: " + outArchivePath;
        return false;
    }
    return true;
}

bool readArchive(const std::string& archivePath,
                 PackageArchive& outArchive,
                 std::string& outErr,
                 bool decompressPayloads) {
    std::ifstream ifs(archivePath, std::ios::binary | std::ios::ate);
    if (!ifs.is_open()) {
        outErr = "无法打开包文件: " + archivePath;
        return false;
    }
    std::streamoff totalOff = ifs.tellg();
    if (totalOff < 16 || totalOff > 512LL * 1024 * 1024) {
        outErr = "无效的 .tzdpkg 文件大小";
        return false;
    }
    ifs.seekg(0, std::ios::beg);
    std::vector<uint8_t> raw(static_cast<size_t>(totalOff));
    if (!ifs.read(reinterpret_cast<char*>(raw.data()), totalOff)) {
        outErr = "读取 .tzdpkg 文件失败";
        return false;
    }

    size_t pos = 0;
    uint32_t magic = 0, version = 0;
    if (!readPod(raw.data(), raw.size(), pos, magic) || !readPod(raw.data(), raw.size(), pos, version)) {
        outErr = "无效的 .tzdpkg 文件头";
        return false;
    }
    if (magic != TZDPKG_MAGIC || version != TZDPKG_VERSION) {
        outErr = "不支持的 .tzdpkg 格式或版本";
        return false;
    }
    if (!readString(raw.data(), raw.size(), pos, outArchive.sha256Hex)) {
        outErr = "读取包校验和失败";
        return false;
    }

    std::string actualSha;
    if (!computeSha256Hex(raw.data() + pos, raw.size() - pos, actualSha) || actualSha != outArchive.sha256Hex) {
        outErr = "包完整性校验失败 (SHA-256 不匹配)";
        return false;
    }

    if (!readString(raw.data(), raw.size(), pos, outArchive.manifestJson)) {
        outErr = "读取包清单失败";
        return false;
    }
    if (!parseManifestJson(outArchive.manifestJson, outArchive.manifest, outErr)) {
        return false;
    }

    uint32_t entryCount = 0;
    if (!readPod(raw.data(), raw.size(), pos, entryCount) || entryCount > 50000) {
        outErr = "读取包文件条目数量失败";
        return false;
    }
    outArchive.entries.clear();
    outArchive.entries.reserve(entryCount);

    for (uint32_t i = 0; i < entryCount; ++i) {
        ArchiveEntry ae;
        uint8_t kindRaw = 0;
        uint64_t compSize = 0;
        if (!readString(raw.data(), raw.size(), pos, ae.relativePath) ||
            !readPod(raw.data(), raw.size(), pos, kindRaw) ||
            !readPod(raw.data(), raw.size(), pos, ae.rawSize) ||
            !readPod(raw.data(), raw.size(), pos, compSize)) {
            outErr = "解析包条目元信息失败";
            return false;
        }
        if (!isSafeRelativePath(ae.relativePath) || pos + compSize > raw.size()) {
            outErr = "检测到不安全的路径或损坏的压缩数据: " + ae.relativePath;
            return false;
        }
        ae.kind = static_cast<EntryKind>(kindRaw);
        if (decompressPayloads && ae.rawSize > 0) {
            ae.data.resize(static_cast<size_t>(ae.rawSize));
            uLongf dstLen = static_cast<uLongf>(ae.rawSize);
            if (uncompress(ae.data.data(), &dstLen, raw.data() + pos, static_cast<uLong>(compSize)) != Z_OK ||
                dstLen != ae.rawSize) {
                outErr = "zlib 解压失败: " + ae.relativePath;
                return false;
            }
        }
        pos += static_cast<size_t>(compSize);
        outArchive.entries.push_back(std::move(ae));
    }
    return true;
}

bool extractArchiveToDir(const PackageArchive& archive,
                         const std::string& destDir,
                         std::string& outErr,
                         void (*onProgress)(size_t, size_t, const std::string&)) {
    std::error_code ec;
    fs::path root = fs::path(destDir);
    fs::create_directories(root, ec);
    if (ec) {
        outErr = "无法创建安装目录: " + destDir;
        return false;
    }

    for (size_t i = 0; i < archive.entries.size(); ++i) {
        const auto& ae = archive.entries[i];
        if (!isSafeRelativePath(ae.relativePath)) {
            outErr = "拒绝不安全路径: " + ae.relativePath;
            return false;
        }
        if (onProgress) onProgress(i + 1, archive.entries.size(), ae.relativePath);
        fs::path target = root / fs::path(ae.relativePath);
        if (target.has_parent_path()) fs::create_directories(target.parent_path(), ec);
        std::ofstream ofs(target, std::ios::binary | std::ios::trunc);
        if (!ofs.is_open()) {
            outErr = "无法写入文件: " + target.string();
            return false;
        }
        if (!ae.data.empty()) {
            ofs.write(reinterpret_cast<const char*>(ae.data.data()), static_cast<std::streamsize>(ae.data.size()));
        }
        if (!ofs.good()) {
            outErr = "写入文件失败: " + target.string();
            return false;
        }
    }

    std::ofstream mfs(root / "tzdpkg.json", std::ios::binary | std::ios::trunc);
    if (mfs.is_open()) {
        mfs.write(archive.manifestJson.data(), static_cast<std::streamsize>(archive.manifestJson.size()));
    }
    return true;
}

} // namespace tzdpkg
