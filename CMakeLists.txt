cmake_minimum_required(VERSION 3.21)
project(DataVersioningSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

if(NOT CMAKE_RUNTIME_OUTPUT_DIRECTORY)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
endif()

find_package(Qt6 COMPONENTS Widgets REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

add_library(dataset_core
    src/core/DatasetVersionManager.cpp
    src/core/DatasetHasher.cpp
    src/core/DuplicateDetector.cpp
    src/core/LabelManager.cpp
    src/core/TimestampGenerator.cpp
)
add_library(dataset_storage
    src/storage/JsonMetadataStore.cpp
    src/storage/MetadataStoreFactory.cpp
)
add_library(dataset_infra
    src/infra/FileOperationService.cpp
    src/infra/Config.cpp
)

target_include_directories(dataset_core PUBLIC include)
target_include_directories(dataset_storage PUBLIC include)
target_include_directories(dataset_infra PUBLIC include)

target_link_libraries(dataset_core
    PRIVATE
        dataset_storage
        dataset_infra
        nlohmann_json::nlohmann_json
)

target_link_libraries(dataset_storage
    PRIVATE
        nlohmann_json::nlohmann_json
)

add_executable(dataset_gui
    src/app/Application.cpp
    src/app/MainWindow.cpp
    src/app/ViewModels.cpp
    src/app/main.cpp
)

target_link_libraries(dataset_gui
    PRIVATE
        dataset_core
        dataset_storage
        dataset_infra
        Qt6::Widgets
)

if(MSVC)
    target_compile_options(dataset_core PRIVATE /W4 /permissive-)
    target_compile_options(dataset_storage PRIVATE /W4 /permissive-)
    target_compile_options(dataset_infra PRIVATE /W4 /permissive-)
    target_compile_options(dataset_gui PRIVATE /W4 /permissive-)
else()
    target_compile_options(dataset_core PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(dataset_storage PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(dataset_infra PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(dataset_gui PRIVATE -Wall -Wextra -Wpedantic)
endif()
