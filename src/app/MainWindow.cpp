#include "app/MainWindow.hpp"

#include <QFileDialog>
#include <QHeaderView>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QWidget>

#include <filesystem>
#include <vector>

#include "app/ViewModels.hpp"
#include "core/DatasetVersionManager.hpp"

namespace app {

namespace {
std::vector<std::string> SplitLabels(const QString& input) {
    std::vector<std::string> labels;
    const auto parts = input.split(',', Qt::SkipEmptyParts);
    labels.reserve(parts.size());
    for (const auto& part : parts) {
        labels.emplace_back(part.trimmed().toStdString());
    }
    return labels;
}
}  // namespace

MainWindow::MainWindow(std::shared_ptr<core::DatasetVersionManager> manager, QWidget* parent)
    : QMainWindow(parent), manager_(std::move(manager)) {
    SetupUi();
    RefreshList();
}

void MainWindow::SetupUi() {
    auto* central = new QWidget(this);
    auto* layout = new QVBoxLayout(central);

    labelInput_ = new QLineEdit(central);
    labelInput_->setPlaceholderText(tr("标签（逗号分隔）"));

    auto* buttonLayout = new QHBoxLayout();
    importButton_ = new QPushButton(tr("导入数据集"), central);
    deleteButton_ = new QPushButton(tr("删除选中版本"), central);
    buttonLayout->addWidget(importButton_);
    buttonLayout->addWidget(deleteButton_);

    table_ = new QTableWidget(central);
    table_->setColumnCount(6);
    table_->setHorizontalHeaderLabels(
        {tr("版本ID"), tr("哈希"), tr("时间"), tr("标签"), tr("路径"), tr("状态")});
    table_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table_->setSelectionBehavior(QAbstractItemView::SelectRows);
    table_->setSelectionMode(QAbstractItemView::SingleSelection);
    table_->setEditTriggers(QAbstractItemView::NoEditTriggers);

    layout->addWidget(labelInput_);
    layout->addLayout(buttonLayout);
    layout->addWidget(table_);

    setCentralWidget(central);

    connect(importButton_, &QPushButton::clicked, this, &MainWindow::OnImportClicked);
    connect(deleteButton_, &QPushButton::clicked, this, &MainWindow::OnDeleteClicked);
}

void MainWindow::OnImportClicked() {
    const auto directory = QFileDialog::getExistingDirectory(this, tr("选择数据集目录"));
    if (directory.isEmpty()) {
        return;
    }

    try {
        const auto labels = SplitLabels(labelInput_->text());
        manager_->StoreDataset(std::filesystem::path(directory.toStdWString()), labels);
        RefreshList();
        QMessageBox::information(this, tr("完成"), tr("数据集导入完成。"));
    } catch (const std::exception& ex) {
        QMessageBox::critical(this, tr("错误"), QString::fromStdString(ex.what()));
    }
}

void MainWindow::OnDeleteClicked() {
    const auto selected = table_->currentRow();
    if (selected < 0) {
        QMessageBox::warning(this, tr("提示"), tr("请选择要删除的版本"));
        return;
    }

    const auto versionId = table_->item(selected, 0)->data(Qt::UserRole).toString();
    if (versionId.isEmpty()) {
        return;
    }

    const auto confirm = QMessageBox::question(this, tr("确认删除"),
                                               tr("确定删除所选版本吗？该操作不可恢复。"));
    if (confirm != QMessageBox::Yes) {
        return;
    }

    try {
        manager_->DeleteVersion(versionId.toStdString());
        RefreshList();
    } catch (const std::exception& ex) {
        QMessageBox::critical(this, tr("错误"), QString::fromStdString(ex.what()));
    }
}

void MainWindow::RefreshList() {
    try {
        const auto records = manager_->ListVersions();
        PopulateTable(ToViewItems(records));
    } catch (const std::exception& ex) {
        QMessageBox::critical(this, tr("错误"), QString::fromStdString(ex.what()));
    }
}

void MainWindow::PopulateTable(const std::vector<ViewVersionItem>& items) {
    table_->setRowCount(static_cast<int>(items.size()));
    for (int row = 0; row < static_cast<int>(items.size()); ++row) {
        const auto& item = items[row];
        auto* versionCell = new QTableWidgetItem(QString::fromStdString(item.versionId));
        versionCell->setData(Qt::UserRole, QString::fromStdString(item.versionId));
        table_->setItem(row, 0, versionCell);
        table_->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(item.hash)));
        table_->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(item.timestamp)));
        table_->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(item.labels)));
        table_->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(item.path)));

        QString status = item.isDuplicate ? tr("重复") : tr("唯一");
        if (item.isDeleted) {
            status = tr("已删除") + QString::fromStdString(" (" + item.deletedTimestamp + ")");
        }
        table_->setItem(row, 5, new QTableWidgetItem(status));
    }
}

}  // namespace app
