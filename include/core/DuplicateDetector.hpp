#pragma once

#include <filesystem>
#include <memory>
#include <optional>
#include <string>

#include "storage/VersionRecord.hpp"

namespace storage {
class MetadataStore;
}

namespace core {
class DatasetHasher;

struct DuplicateInfo {
    bool exists{};
    std::string hash;
    std::optional<storage::VersionRecord> matched;
};

class DuplicateDetector {
public:
    DuplicateDetector(std::shared_ptr<DatasetHasher> hasher,
                      std::shared_ptr<storage::MetadataStore> store);

    DuplicateInfo Check(const std::filesystem::path& datasetPath) const;

private:
    std::shared_ptr<DatasetHasher> hasher_;
    std::shared_ptr<storage::MetadataStore> store_;
};

}  // namespace core
