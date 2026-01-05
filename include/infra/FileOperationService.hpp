#pragma once

#include <filesystem>
#include <string>

namespace infra {

class FileOperationService {
public:
    explicit FileOperationService(std::filesystem::path dataRoot);

    std::filesystem::path PrepareStoragePath(const std::string& timestamp,
                                             const std::string& hash) const;

    std::uintmax_t CopyDataset(const std::filesystem::path& source,
                               const std::filesystem::path& destination) const;

    void DeleteDataset(const std::filesystem::path& path) const;

private:
    std::filesystem::path dataRoot_;
};

}  // namespace infra
