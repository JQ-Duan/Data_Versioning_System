#pragma once

#include <filesystem>
#include <mutex>

#include "storage/MetadataStore.hpp"

namespace storage {

class JsonMetadataStore : public MetadataStore {
public:
    explicit JsonMetadataStore(std::filesystem::path metadataRoot);

    VersionRecord InsertVersion(const VersionRecord& record) override;
    void InsertDeletionRecord(const VersionRecord& record, const std::string& timestamp) override;
    std::optional<VersionRecord> FindByVersionId(const std::string& versionId) const override;
    std::optional<VersionRecord> FindByHash(const std::string& hash) const override;
    std::vector<VersionRecord> LoadAll() const override;

private:
    std::filesystem::path EnsureDateFolder(const std::string& date) const;
    std::filesystem::path BuildMetadataFilePath(const std::string& timestamp,
                                                const std::string& suffix) const;

    std::filesystem::path metadataRoot_;
    mutable std::mutex mutex_;
};

}  // namespace storage
