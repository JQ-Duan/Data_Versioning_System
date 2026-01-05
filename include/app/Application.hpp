#pragma once

#include <memory>

#include "infra/Config.hpp"

namespace infra {
struct Config;
class FileOperationService;
}  // namespace infra

namespace core {
class DatasetVersionManager;
}  // namespace core

namespace app {

class Application {
public:
    explicit Application(infra::Config config);
    int Run(int& argc, char** argv);

private:
    infra::Config config_;
};

}  // namespace app
