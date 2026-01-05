#pragma once

#include <memory>
#include <filesystem>

namespace storage {

class MetadataStore;

std::shared_ptr<MetadataStore> CreateJsonMetadataStore(const std::filesystem::path& metadataRoot);

}  // namespace storage
