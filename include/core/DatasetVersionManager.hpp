#pragma once

#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#include "infra/Config.hpp"
#include "storage/MetadataStore.hpp"
#include "storage/VersionRecord.hpp"

namespace infra {
class FileOperationService;
}  // namespace infra

namespace core {

class DatasetHasher;
class DuplicateDetector;
class LabelManager;
class TimestampGenerator;

struct StoreResult {
    storage::VersionRecord record;
    bool isDuplicate;
};

class DatasetVersionManager {
public:
    DatasetVersionManager(std::shared_ptr<storage::MetadataStore> metadataStore,
                          std::shared_ptr<infra::FileOperationService> fileService,
                          std::shared_ptr<DatasetHasher> hasher,
                          infra::Config config);

    StoreResult StoreDataset(const std::filesystem::path& datasetPath,
                             std::vector<std::string> labels);

    void DeleteVersion(const std::string& versionId);

    std::vector<storage::VersionRecord> ListVersions() const;

private:
    std::shared_ptr<storage::MetadataStore> metadataStore_;
    std::shared_ptr<infra::FileOperationService> fileService_;
    std::shared_ptr<DatasetHasher> hasher_;
    std::unique_ptr<DuplicateDetector> duplicateDetector_;
    std::unique_ptr<LabelManager> labelManager_;
    infra::Config config_;
};

}  // namespace core
