#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace storage {

struct VersionRecord {
    std::string versionId;
    std::string hash;
    std::string timestamp;
    std::optional<std::string> deletedTimestamp;
    std::vector<std::string> labels;
    std::filesystem::path originalPath;
    std::filesystem::path storedPath;
    std::uintmax_t sizeBytes{};
    bool isDuplicate{};
    bool isDeleted{};
};

}  // namespace storage
