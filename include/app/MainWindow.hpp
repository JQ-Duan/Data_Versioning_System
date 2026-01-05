#pragma once

#include <memory>
#include <vector>

#include <QMainWindow>

#include "app/ViewModels.hpp"

QT_BEGIN_NAMESPACE
class QPushButton;
class QLineEdit;
class QTableWidget;
class QTableWidgetItem;
QT_END_NAMESPACE

namespace core {
class DatasetVersionManager;
}

namespace app {

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(std::shared_ptr<core::DatasetVersionManager> manager,
                        QWidget* parent = nullptr);

private slots:
    void OnImportClicked();
    void OnDeleteClicked();
    void RefreshList();

private:
    void SetupUi();
    void PopulateTable(const std::vector<ViewVersionItem>& items);

    std::shared_ptr<core::DatasetVersionManager> manager_;
    QPushButton* importButton_;
    QPushButton* deleteButton_;
    QLineEdit* labelInput_;
    QTableWidget* table_;
};

}  // namespace app
