#pragma once

#include <optional>
#include <string>
#include <vector>

#include "storage/VersionRecord.hpp"

namespace storage {

class MetadataStore {
public:
    virtual ~MetadataStore() = default;

    virtual VersionRecord InsertVersion(const VersionRecord& record) = 0;
    virtual void InsertDeletionRecord(const VersionRecord& record,
                                      const std::string& timestamp) = 0;
    virtual std::optional<VersionRecord> FindByVersionId(const std::string& versionId) const = 0;
    virtual std::optional<VersionRecord> FindByHash(const std::string& hash) const = 0;
    virtual std::vector<VersionRecord> LoadAll() const = 0;
};

}  // namespace storage
