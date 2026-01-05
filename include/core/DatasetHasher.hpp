#pragma once

#include <filesystem>
#include <string>

namespace core {

class DatasetHasher {
public:
    DatasetHasher() = default;

    std::string ComputeHash(const std::filesystem::path& datasetPath) const;
};

}  // namespace core
