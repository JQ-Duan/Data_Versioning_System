#include "core/DuplicateDetector.hpp"

#include <filesystem>
#include <stdexcept>

#include "core/DatasetHasher.hpp"
#include "storage/MetadataStore.hpp"

namespace core {

DuplicateDetector::DuplicateDetector(std::shared_ptr<DatasetHasher> hasher,
                                     std::shared_ptr<storage::MetadataStore> store)
    : hasher_(std::move(hasher)), store_(std::move(store)) {}

DuplicateInfo DuplicateDetector::Check(const std::filesystem::path& datasetPath) const {
    if (!hasher_) {
        throw std::runtime_error("DatasetHasher not initialized");
    }

    auto hash = hasher_->ComputeHash(datasetPath);
    DuplicateInfo info;
    info.hash = hash;
    if (hash.empty()) {
        return info;
    }

    if (store_) {
        info.matched = store_->FindByHash(hash);
        info.exists = info.matched.has_value();
    }
    return info;
}

}  // namespace core
