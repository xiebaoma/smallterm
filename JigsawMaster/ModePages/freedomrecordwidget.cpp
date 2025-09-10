#include "Freedomrecordwidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QComboBox>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QMessageBox>
#include <QDateTime>
#include <QDebug>

FreedomRecordWidget::FreedomRecordWidget(QWidget *parent)
    : QWidget(parent)
    , mainLayout(nullptr)
    , filterGroupBox(nullptr)
    , imageComboBox(nullptr)
    , difficultyComboBox(nullptr)
    , filterButton(nullptr)
    , backButton(nullptr)
    , recordsTable(nullptr)
{
    setupUI();
    setupConnections();
    loadFilterOptions();
    refreshTable(); // 初始化时加载所有记录
}

FreedomRecordWidget::~FreedomRecordWidget()
{
}

void FreedomRecordWidget::setupUI()
{
    mainLayout = new QVBoxLayout(this);

    // 筛选区域
    filterGroupBox = new QGroupBox("筛选条件", this);
    filterGroupBox->setStyleSheet("QGroupBox { "
                                  "font-size: 16px; font-weight: bold; color: #2c3e50; "
                                  "border: 2px solid #bdc3c7; border-radius: 8px; "
                                  "margin-top: 10px; padding-top: 15px; } "
                                  "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 10px; }");

    QHBoxLayout *filterLayout = new QHBoxLayout(filterGroupBox);

    // 图片筛选
    QLabel *imageLabel = new QLabel("图片:", filterGroupBox);
    imageComboBox = new QComboBox(filterGroupBox);
    imageComboBox->setMinimumWidth(150);

    // 难度筛选
    QLabel *difficultyLabel = new QLabel("难度:", filterGroupBox);
    difficultyComboBox = new QComboBox(filterGroupBox);
    difficultyComboBox->setMinimumWidth(100);
    difficultyComboBox->addItem("所有难度", "");
    difficultyComboBox->addItem("3x3", "3x3");
    difficultyComboBox->addItem("4x4", "4x4");
    difficultyComboBox->addItem("5x5", "5x5");
    difficultyComboBox->addItem("三角形", "三角形");
    difficultyComboBox->addItem("3x3旋转", "3x3旋转");

    filterButton = new QPushButton("查询", filterGroupBox);
    filterButton->setStyleSheet("QPushButton { "
                                "font-size: 14px; background-color: #3498db; color: white; "
                                "border: none; border-radius: 4px; padding: 5px 15px; } "
                                "QPushButton:hover { background-color: #2980b9; }");

    filterLayout->addWidget(imageLabel);
    filterLayout->addWidget(imageComboBox);
    filterLayout->addSpacing(20);
    filterLayout->addWidget(difficultyLabel);
    filterLayout->addWidget(difficultyComboBox);
    filterLayout->addSpacing(20);
    filterLayout->addWidget(filterButton);
    filterLayout->addStretch();

    // 记录表格
    recordsTable = new QTableWidget(this);
    recordsTable->setColumnCount(5);
    recordsTable->setHorizontalHeaderLabels(QStringList() << "用户名" << "图片" << "难度" << "用时(秒)" << "完成时间");
    recordsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    recordsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    recordsTable->setAlternatingRowColors(true);
    recordsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    recordsTable->verticalHeader()->setVisible(false);
    recordsTable->setStyleSheet("QTableWidget { "
                                "gridline-color: #bdc3c7; "
                                "font-size: 12px; } "
                                "QHeaderView::section { "
                                "background-color: #ecf0f1; "
                                "padding: 4px; "
                                "border: 1px solid #bdc3c7; }");

    // 底部按钮
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    backButton = new QPushButton("返回", this);
    backButton->setStyleSheet("QPushButton { "
                              "font-size: 16px; background-color: #e74c3c; color: white; "
                              "border: none; border-radius: 8px; padding: 10px 20px; } "
                              "QPushButton:hover { background-color: #c0392b; }");

    buttonLayout->addStretch();
    buttonLayout->addWidget(backButton);
    buttonLayout->addStretch();

    // 主布局
    mainLayout->addWidget(filterGroupBox);
    mainLayout->addWidget(recordsTable, 1); // 表格占据剩余空间
    mainLayout->addLayout(buttonLayout);

    setLayout(mainLayout);
}

void FreedomRecordWidget::setupConnections()
{
    connect(filterButton, &QPushButton::clicked, this, &FreedomRecordWidget::onFilterChanged);
    connect(backButton, &QPushButton::clicked, this, &FreedomRecordWidget::onBackClicked);
}

void FreedomRecordWidget::loadFilterOptions()
{
    // 从数据库获取图片映射
    DatabaseManager* dbManager = DatabaseManager::getInstance();
    imageMap = dbManager->getImageMap();

    imageComboBox->clear();
    imageComboBox->addItem("所有图片", -1);

    // 填充图片下拉框
    QMap<int, QString>::const_iterator it;
    for (it = imageMap.constBegin(); it != imageMap.constEnd(); ++it) {
        imageComboBox->addItem(it.value(), it.key());
    }
}

QString FreedomRecordWidget::getImageNameById(int imageId) const
{
    return imageMap.value(imageId, "未知图片");
}

void FreedomRecordWidget::refreshTable()
{
    DatabaseManager* dbManager = DatabaseManager::getInstance();

    // 获取筛选条件
    int selectedImageId = imageComboBox->currentData().toInt();
    QString selectedDifficulty = difficultyComboBox->currentData().toString();

    // 获取记录
    if (selectedImageId == -1 && selectedDifficulty.isEmpty()) {
        currentRecords = dbManager->getAllFreedomRecords();
    } else {
        currentRecords = dbManager->getFreedomRecordsFiltered(
            selectedImageId == -1 ? 0 : selectedImageId,
            selectedDifficulty
            );
    }

    // 清空表格
    recordsTable->setRowCount(0);

    // 填充表格
    for (const FreedomRecord &record : currentRecords) {
        int row = recordsTable->rowCount();
        recordsTable->insertRow(row);

        recordsTable->setItem(row, 0, new QTableWidgetItem(record.username));
        recordsTable->setItem(row, 1, new QTableWidgetItem(getImageNameById(record.imageId)));
        recordsTable->setItem(row, 2, new QTableWidgetItem(record.difficulty));
        recordsTable->setItem(row, 3, new QTableWidgetItem(QString::number(record.completionTime)));
        recordsTable->setItem(row, 4, new QTableWidgetItem(record.timestamp.toString("yyyy-MM-dd hh:mm:ss")));

        // 设置居中显示
        for (int col = 0; col < 5; ++col) {
            recordsTable->item(row, col)->setTextAlignment(Qt::AlignCenter);
        }
    }

    // 按时间降序排序（最新的在前面）
    recordsTable->sortByColumn(4, Qt::DescendingOrder);
}

void FreedomRecordWidget::onFilterChanged()
{
    refreshTable();
}

void FreedomRecordWidget::onBackClicked()
{
   emit backToRecordMenu();
}
