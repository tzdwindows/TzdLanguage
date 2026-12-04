#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace tzdpkg {

enum class EntryKind : uint8_t {
    Asset = 0,
    NativeDll = 1,
    TzdScript = 2
};

struct PackageManifest {
    std::string name;
    std::string version = "1.0.0";
    std::string description;
    std::string author;
    std::string entry = "src/main.tzd";
    std::vector<std::string> nativeDlls;
    std::vector<std::string> nativeWin;
    std::vector<std::string> nativeLinux;
    std::vector<std::string> nativeMacos;
    std::vector<std::string> cacheTargets;
};

struct ArchiveEntry {
    std::string relativePath;
    EntryKind kind = EntryKind::Asset;
    uint64_t rawSize = 0;
    std::vector<uint8_t> data;
};

struct PackageArchive {
    PackageManifest manifest;
    std::string manifestJson;
    std::string sha256Hex;
    std::vector<ArchiveEntry> entries;
};

bool parseManifestJson(const std::string& jsonText, PackageManifest& outManifest, std::string& outErr);
std::string serializeManifestJson(const PackageManifest& manifest);

bool computeSha256Hex(const uint8_t* data, size_t len, std::string& outHex);

bool packDirectoryToArchive(const std::string& projectDir,
                            const std::string& outArchivePath,
                            PackageArchive& outInfo,
                            std::string& outErr,
                            void (*onProgress)(size_t cur, size_t total, const std::string& item) = nullptr);

bool readArchive(const std::string& archivePath,
                 PackageArchive& outArchive,
                 std::string& outErr,
                 bool decompressPayloads = true);

bool extractArchiveToDir(const PackageArchive& archive,
                         const std::string& destDir,
                         std::string& outErr,
                         void (*onProgress)(size_t cur, size_t total, const std::string& item) = nullptr);

} // namespace tzdpkg
