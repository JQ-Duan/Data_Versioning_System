#include "core/DatasetVersionManager.hpp"

#include <filesystem>
#include <stdexcept>
#include <utility>

#include "core/DatasetHasher.hpp"
#include "core/DuplicateDetector.hpp"
#include "core/LabelManager.hpp"
#include "core/TimestampGenerator.hpp"
#include "infra/Config.hpp"
#include "infra/FileOperationService.hpp"

namespace core {

DatasetVersionManager::DatasetVersionManager(
    std::shared_ptr<storage::MetadataStore> metadataStore,
    std::shared_ptr<infra::FileOperationService> fileService,
    std::shared_ptr<DatasetHasher> hasher,
    infra::Config config)
    : metadataStore_(std::move(metadataStore)),
      fileService_(std::move(fileService)),
      hasher_(std::move(hasher)),
      duplicateDetector_(std::make_unique<DuplicateDetector>(hasher_, metadataStore_)),
      labelManager_(std::make_unique<LabelManager>()),
      config_(std::move(config)) {
    if (!metadataStore_ || !fileService_ || !hasher_) {
        throw std::invalid_argument("DatasetVersionManager dependencies must not be null");
    }
}

StoreResult DatasetVersionManager::StoreDataset(const std::filesystem::path& datasetPath,
                                                std::vector<std::string> labels) {
    if (datasetPath.empty()) {
        throw std::invalid_argument("datasetPath is empty");
    }
    if (!std::filesystem::exists(datasetPath)) {
        throw std::runtime_error("Dataset path does not exist: " + datasetPath.string());
    }

    const auto timestamp = TimestampGenerator::NowCompact();
    const auto dateFolder = TimestampGenerator::TodayDateFolder();

    auto normalizedLabels = labelManager_->Normalize(std::move(labels));

    const auto duplicateInfo = duplicateDetector_->Check(datasetPath);
    auto destination = fileService_->PrepareStoragePath(timestamp, duplicateInfo.hash);
    const auto size = fileService_->CopyDataset(datasetPath, destination);

    storage::VersionRecord record;
    record.versionId = timestamp + "-" + duplicateInfo.hash;
    record.hash = duplicateInfo.hash;
    record.timestamp = timestamp;
    record.labels = normalizedLabels;
    record.originalPath = datasetPath;
    record.storedPath = destination;
    record.sizeBytes = size;
    record.isDuplicate = duplicateInfo.exists;

    auto storedRecord = metadataStore_->InsertVersion(record);
    return {storedRecord, duplicateInfo.exists};
}

void DatasetVersionManager::DeleteVersion(const std::string& versionId) {
    if (versionId.empty()) {
        throw std::invalid_argument("versionId is empty");
    }

    auto record = metadataStore_->FindByVersionId(versionId);
    if (!record) {
        throw std::runtime_error("Version ID not found: " + versionId);
    }
    if (record->isDeleted) {
        return;
    }

    fileService_->DeleteDataset(record->storedPath);
    metadataStore_->InsertDeletionRecord(*record, TimestampGenerator::NowCompact());
}

std::vector<storage::VersionRecord> DatasetVersionManager::ListVersions() const {
    return metadataStore_->LoadAll();
}

}  // namespace core
