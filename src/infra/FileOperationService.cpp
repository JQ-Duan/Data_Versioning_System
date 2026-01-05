#include "infra/FileOperationService.hpp"

#include <filesystem>
#include <stdexcept>

namespace infra {
namespace {

std::uintmax_t CopyRecursive(const std::filesystem::path& source,
                             const std::filesystem::path& destination) {
    if (!std::filesystem::exists(source)) {
        throw std::runtime_error("Source dataset does not exist: " + source.string());
    }

    std::uintmax_t totalSize = 0;
    std::filesystem::create_directories(destination);

    if (std::filesystem::is_regular_file(source)) {
        std::filesystem::copy_file(source, destination / source.filename(),
                                   std::filesystem::copy_options::overwrite_existing);
        return std::filesystem::file_size(source);
    }

    for (const auto& entry : std::filesystem::recursive_directory_iterator(source)) {
        const auto relative = std::filesystem::relative(entry.path(), source);
        const auto targetPath = destination / relative;
        if (entry.is_directory()) {
            std::filesystem::create_directories(targetPath);
        } else if (entry.is_regular_file()) {
            std::filesystem::create_directories(targetPath.parent_path());
            std::filesystem::copy_file(entry.path(), targetPath,
                                       std::filesystem::copy_options::overwrite_existing);
            totalSize += std::filesystem::file_size(entry.path());
        }
    }
    return totalSize;
}

}  // namespace

FileOperationService::FileOperationService(std::filesystem::path dataRoot)
    : dataRoot_(std::move(dataRoot)) {
    std::filesystem::create_directories(dataRoot_);
}

std::filesystem::path FileOperationService::PrepareStoragePath(const std::string& timestamp,
                                                               const std::string& hash) const {
    auto destination = dataRoot_ / (timestamp + "_" + hash);
    std::filesystem::create_directories(destination);
    return destination;
}

std::uintmax_t FileOperationService::CopyDataset(const std::filesystem::path& source,
                                                 const std::filesystem::path& destination) const {
    return CopyRecursive(source, destination);
}

void FileOperationService::DeleteDataset(const std::filesystem::path& path) const {
    if (std::filesystem::exists(path)) {
        std::filesystem::remove_all(path);
    }
}

}  // namespace infra
