#include "storage/JsonMetadataStore.hpp"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <unordered_map>
#include <vector>

#include <nlohmann/json.hpp>

namespace storage {

namespace {
constexpr auto kStore = "store";
constexpr auto kDelete = "delete";

nlohmann::json ToJson(const VersionRecord& record) {
    nlohmann::json json;
    json["version_id"] = record.versionId;
    json["hash"] = record.hash;
    json["timestamp"] = record.timestamp;
    if (record.deletedTimestamp) {
        json["deleted_timestamp"] = *record.deletedTimestamp;
    }
    json["labels"] = record.labels;
    json["original_path"] = record.originalPath.string();
    json["stored_path"] = record.storedPath.string();
    json["size_bytes"] = record.sizeBytes;
    json["is_duplicate"] = record.isDuplicate;
    json["is_deleted"] = record.isDeleted;
    return json;
}

VersionRecord FromJson(const nlohmann::json& json) {
    VersionRecord record;
    record.versionId = json.value("version_id", "");
    record.hash = json.value("hash", "");
    record.timestamp = json.value("timestamp", "");
    if (json.contains("deleted_timestamp")) {
        record.deletedTimestamp = json["deleted_timestamp"].get<std::string>();
    }
    record.labels = json.value("labels", std::vector<std::string>{});
    record.originalPath = json.value("original_path", "");
    record.storedPath = json.value("stored_path", "");
    record.sizeBytes = json.value("size_bytes", 0ull);
    record.isDuplicate = json.value("is_duplicate", false);
    record.isDeleted = json.value("is_deleted", false);
    return record;
}

std::string ExtractDate(const std::string& timestamp) {
    if (timestamp.size() < 8) {
        throw std::runtime_error("Invalid timestamp format");
    }
    return timestamp.substr(0, 8);
}

}  // namespace

JsonMetadataStore::JsonMetadataStore(std::filesystem::path metadataRoot)
    : metadataRoot_(std::move(metadataRoot)) {
    std::filesystem::create_directories(metadataRoot_);
}

VersionRecord JsonMetadataStore::InsertVersion(const VersionRecord& record) {
    std::scoped_lock lock(mutex_);
    auto filePath = BuildMetadataFilePath(record.timestamp, "insert");

    nlohmann::json payload;
    payload["operation"] = kStore;
    payload["record"] = ToJson(record);

    std::ofstream file(filePath);
    if (!file) {
        throw std::runtime_error("Failed to write metadata: " + filePath.string());
    }
    file << std::setw(4) << payload;
    return record;
}

void JsonMetadataStore::InsertDeletionRecord(const VersionRecord& record,
                                             const std::string& timestamp) {
    std::scoped_lock lock(mutex_);
    auto filePath = BuildMetadataFilePath(timestamp, "delete");

    nlohmann::json payload;
    payload["operation"] = kDelete;
    auto jsonRecord = ToJson(record);
    jsonRecord["deleted_timestamp"] = timestamp;
    jsonRecord["is_deleted"] = true;
    payload["record"] = jsonRecord;

    std::ofstream file(filePath);
    if (!file) {
        throw std::runtime_error("Failed to write deletion metadata: " + filePath.string());
    }
    file << std::setw(4) << payload;
}

std::optional<VersionRecord> JsonMetadataStore::FindByHash(const std::string& hash) const {
    auto all = LoadAll();
    for (const auto& record : all) {
        if (record.hash == hash) {
            return record;
        }
    }
    return std::nullopt;
}

std::optional<VersionRecord> JsonMetadataStore::FindByVersionId(const std::string& versionId) const {
    auto all = LoadAll();
    for (const auto& record : all) {
        if (record.versionId == versionId) {
            return record;
        }
    }
    return std::nullopt;
}

std::vector<VersionRecord> JsonMetadataStore::LoadAll() const {
    std::scoped_lock lock(mutex_);
    std::vector<VersionRecord> records;

    if (!std::filesystem::exists(metadataRoot_)) {
        return records;
    }

    std::vector<std::filesystem::path> files;
    for (auto& dateDir : std::filesystem::directory_iterator(metadataRoot_)) {
        if (dateDir.is_directory()) {
            for (auto& file : std::filesystem::directory_iterator(dateDir.path())) {
                if (file.is_regular_file() && file.path().extension() == ".json") {
                    files.push_back(file.path());
                }
            }
        }
    }

    std::sort(files.begin(), files.end());

    std::unordered_map<std::string, VersionRecord> byId;
    for (const auto& file : files) {
        std::ifstream in(file);
        if (!in) {
            continue;
        }

        nlohmann::json payload;
        in >> payload;
        if (!payload.contains("operation")) {
            continue;
        }

        auto record = FromJson(payload["record"]);
        auto id = record.versionId;
        if (payload["operation"] == kStore) {
            byId[id] = record;
        } else if (payload["operation"] == kDelete) {
            auto it = byId.find(id);
            if (it != byId.end()) {
                it->second.isDeleted = true;
                it->second.deletedTimestamp = record.deletedTimestamp;
            }
        }
    }

    records.reserve(byId.size());
    for (auto& [_, rec] : byId) {
        records.push_back(rec);
    }
    std::sort(records.begin(), records.end(),
              [](const VersionRecord& a, const VersionRecord& b) { return a.timestamp < b.timestamp; });
    return records;
}

std::filesystem::path JsonMetadataStore::EnsureDateFolder(const std::string& date) const {
    auto dateDir = metadataRoot_ / date;
    std::filesystem::create_directories(dateDir);
    return dateDir;
}

std::filesystem::path JsonMetadataStore::BuildMetadataFilePath(const std::string& timestamp,
                                                               const std::string& suffix) const {
    auto date = ExtractDate(timestamp);
    auto folder = EnsureDateFolder(date);
    return folder / (timestamp + "_" + suffix + ".json");
}

}  // namespace storage
