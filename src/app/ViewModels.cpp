#include "app/ViewModels.hpp"

#include <sstream>

#include "storage/VersionRecord.hpp"

namespace app {

std::vector<ViewVersionItem> ToViewItems(const std::vector<storage::VersionRecord>& records) {
    std::vector<ViewVersionItem> items;
    items.reserve(records.size());

    for (const auto& record : records) {
        ViewVersionItem item;
        item.versionId = record.versionId;
        item.hash = record.hash;
        item.timestamp = record.timestamp;
        item.deletedTimestamp = record.deletedTimestamp.value_or("");
        item.isDeleted = record.isDeleted;
        item.isDuplicate = record.isDuplicate;
        item.path = record.storedPath.string();

        std::ostringstream oss;
        for (std::size_t i = 0; i < record.labels.size(); ++i) {
            if (i != 0) {
                oss << ", ";
            }
            oss << record.labels[i];
        }
        item.labels = oss.str();

        items.push_back(std::move(item));
    }

    return items;
}

}  // namespace app
