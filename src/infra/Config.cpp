#include "infra/Config.hpp"

#include <filesystem>

namespace infra {

Config Config::Default() {
    Config cfg;
    const auto cwd = std::filesystem::current_path();
    cfg.dataRoot = cwd / "data";
    cfg.metadataRoot = cwd / "metadata";
    cfg.appName = "Data Versioning System";
    std::filesystem::create_directories(cfg.dataRoot);
    std::filesystem::create_directories(cfg.metadataRoot);
    return cfg;
}

}  // namespace infra
