#pragma once

#include <filesystem>
#include <string>

namespace infra {

struct Config {
    std::filesystem::path dataRoot;
    std::filesystem::path metadataRoot;
    std::string appName;

    static Config Default();
};

}  // namespace infra
