# Data Versioning System (GUI)

该项目实现一个用于管理数据集版本的桌面 GUI 应用，满足以下需求：

- **集中管理**：所有数据集的导入、删除、查看都必须通过图形界面完成。
- **版本留痕**：每次导入都基于时间戳创建新的存储目录，并计算内容哈希以检测重复。
- **元数据分片**：所有元数据根据时间戳保存在独立的 JSON 文件中（`metadata/<date>/<timestamp>.json`），便于追溯与审计。
- **层级架构**：严格划分 App / Core / Storage / Infra 多层模块，便于扩展与测试。

## 架构概览

```
include/
├─ app/          # GUI 入口层（Qt）
├─ core/         # 业务协调：版本管理、哈希、标签处理
├─ storage/      # 元数据接口与 JSON 实现
└─ infra/        # 配置、文件系统操作封装
```

- `DatasetVersionManager` 是核心门面，负责与 GUI 交互。
- `JsonMetadataStore` 将版本信息写入分日期的 JSON 文件并提供查询接口。
- `FileOperationService` 统一处理目录创建、数据集复制与删除，防止绕过 GUI。
- GUI 通过 `MainWindow`/`ViewModels` 调用核心逻辑，并以列表方式展示所有版本。

## 主要功能

1. **导入数据集**
   - 选择一个目录 → 计算整体哈希 → 检测是否重复。
   - 根据当前时间戳创建 `data_root/<timestamp>_<hash>/` 目录，并复制原始数据。
   - 将元数据写入 `metadata/<date>/<timestamp>.json`，含标签、大小、重复标记等。
2. **删除版本**
   - 在 GUI 中选择版本 → 调用核心逻辑删除物理文件并追加删除记录 JSON。
3. **展示与刷新**
   - GUI 启动时加载所有 JSON 元数据，显示在列表中。

## 构建说明

### 依赖
- C++20 编译器（MSVC 2022 / Clang 15 / GCC 11+）
- CMake ≥ 3.21
- Qt 6 Widgets 模块
- [nlohmann/json](https://github.com/nlohmann/json)（可通过 vcpkg 或包管理器安装）

确保 CMake 能找到依赖，例如：
```powershell
setx CMAKE_PREFIX_PATH "C:/Qt/6.6.0/msvc2019_64"
```
或使用 vcpkg toolchain。

### 构建步骤
```powershell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --target dataset_gui
```
构建完成后，`build/bin/dataset_gui` 即可运行。

## 运行
- 首次运行会在配置中指定的 `data_root` / `metadata_root` 创建目录（默认位于项目根 `data/` 与 `metadata/`）。
- 点击 **“导入数据集”** 选择任何目录；可输入逗号分隔标签。
- 所有版本都会列在窗口中，双击可查看详细信息（哈希、路径、标签）。

## 后续可拓展点
1. 支持更多元数据（例如来源、负责人、校验状态）。
2. 引入访问控制或多用户协作。
3. 为 JSON 元数据建立索引文件以提升大规模查询性能。
4. 增加差异对比、版本回滚等高级功能。

## 目录结构
```
CMakeLists.txt
README.md
include/
src/
tests/
data/          # 运行时生成
metadata/      # 运行时生成
```

> 当前实现提供可运行的基础功能，方便后续在此框架上继续扩展。
