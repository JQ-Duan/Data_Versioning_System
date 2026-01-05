#include "app/Application.hpp"

#include <QApplication>

#include <memory>

#include "app/MainWindow.hpp"
#include "core/DatasetHasher.hpp"
#include "core/DatasetVersionManager.hpp"
#include "infra/Config.hpp"
#include "infra/FileOperationService.hpp"
#include "storage/MetadataStoreFactory.hpp"

namespace app {

Application::Application(infra::Config config) : config_(std::move(config)) {}

int Application::Run(int& argc, char** argv) {
    QApplication qtApp(argc, argv);

    auto metadataStore = storage::CreateJsonMetadataStore(config_.metadataRoot);
    auto fileService = std::make_shared<infra::FileOperationService>(config_.dataRoot);
    auto hasher = std::make_shared<core::DatasetHasher>();
    auto manager = std::make_shared<core::DatasetVersionManager>(metadataStore, fileService, hasher, config_);

    MainWindow mainWindow(manager);
    mainWindow.setWindowTitle(QString::fromStdString(config_.appName));
    mainWindow.resize(1024, 640);
    mainWindow.show();

    return qtApp.exec();
}

}  // namespace app
