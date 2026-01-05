#pragma once

#include <string>
#include <vector>

namespace storage {
struct VersionRecord;
}

namespace app {

struct ViewVersionItem {
    std::string versionId;
    std::string hash;
    std::string timestamp;
    std::string deletedTimestamp;
    std::string labels;
    std::string path;
    bool isDuplicate{};
    bool isDeleted{};
};

std::vector<ViewVersionItem> ToViewItems(const std::vector<storage::VersionRecord>& records);

}  // namespace app
