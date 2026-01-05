#include "storage/MetadataStoreFactory.hpp"

#include <memory>

#include "storage/JsonMetadataStore.hpp"

namespace storage {

std::shared_ptr<MetadataStore> CreateJsonMetadataStore(const std::filesystem::path& metadataRoot) {
    return std::make_shared<JsonMetadataStore>(metadataRoot);
}

}  // namespace storage
