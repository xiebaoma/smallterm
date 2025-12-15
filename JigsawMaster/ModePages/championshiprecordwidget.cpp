#include "championshiprecordwidget.h"
#include <QFontDatabase>
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include <QHeaderView>
#include <QCoreApplication>
#include <QDebug>
#include <QDir>

QString returnRealPath()
{
    QString path = QDir::currentPath();
    QDir dir(path);
    dir.cdUp();
    dir.cdUp();
    path = dir.path();
    return path;
}

ChampionshipRecordWidget::ChampionshipRecordWidget(QWidget *parent)
    : QWidget(parent)
    , mainLayout(nullptr)
    , titleLabel(nullptr)
    , placeholderLabel(nullptr)
    , difficultyComboBox(nullptr)
    , recordsTable(nullptr)
    , backButton(nullptr)
    , refreshButton(nullptr)
    , cloudService(nullptr)
{
    if (!initDatabase()) {
        QMessageBox::critical(this, "数据库错误", "无法初始化数据库！");
    }
    
    // 初始化云端排名服务
    cloudService = new CloudRankingService(this);
    connect(cloudService, &CloudRankingService::querySuccess, this, [this](const QVector<CloudRecord> &records) {
        // 更新表格显示云端记录
        recordsTable->setRowCount(0);
        int row = 0;
        for (const CloudRecord &record : records) {
            if (row >= 5) break; // 只显示前5名
            recordsTable->insertRow(row);
            recordsTable->setItem(row, 0, new QTableWidgetItem(QString::number(row + 1)));
            recordsTable->setItem(row, 1, new QTableWidgetItem(record.username));
            recordsTable->setItem(row, 2, new QTableWidgetItem(QString::number(record.firstTime)));
            recordsTable->setItem(row, 3, new QTableWidgetItem(QString::number(record.secondTime)));
            recordsTable->setItem(row, 4, new QTableWidgetItem(QString::number(record.thirdTime)));
            recordsTable->setItem(row, 5, new QTableWidgetItem(QString::number(record.totalTime)));
            recordsTable->setItem(row, 6, new QTableWidgetItem(record.timestamp));
            row++;
        }
        // 填充剩余行
        while (row < 5) {
            recordsTable->insertRow(row);
            recordsTable->setItem(row, 0, new QTableWidgetItem(QString::number(row + 1)));
            recordsTable->setItem(row, 1, new QTableWidgetItem("-"));
            recordsTable->setItem(row, 2, new QTableWidgetItem("-"));
            recordsTable->setItem(row, 3, new QTableWidgetItem("-"));
            recordsTable->setItem(row, 4, new QTableWidgetItem("-"));
            recordsTable->setItem(row, 5, new QTableWidgetItem("-"));
            recordsTable->setItem(row, 6, new QTableWidgetItem("-"));
            row++;
        }
    });
    connect(cloudService, &CloudRankingService::queryFailed, this, [this](const QString &error) {
        QMessageBox::warning(this, "查询失败", QString("从云端查询记录失败：%1\n将显示本地记录").arg(error));
        // 查询失败时加载本地记录
        loadTopRecords(difficultyComboBox->currentText());
    });
    
    setupUI();
    setupConnections();
    // 默认从云端加载3x3难度记录
    loadTopRecordsFromCloud("3x3");
}

ChampionshipRecordWidget::~ChampionshipRecordWidget()
{
    db.close();
}

bool ChampionshipRecordWidget::initDatabase()
{
    QString path = returnRealPath();
    QString full_path = path + "/localDatabase.db";
    db = QSqlDatabase::addDatabase("QSQLITE", "record_db_connection");
    db.setDatabaseName(full_path);

    if (!db.open()) {
        qDebug() << "Database open error: " << db.lastError().text() << full_path;
        return false;
    }
    return true;
}

void ChampionshipRecordWidget::setupUI()
{
    mainLayout = new QVBoxLayout(this);
    QString fontFamily = "Monotype Corsiva";
    QFontDatabase database;
    int fontId = QFontDatabase().addApplicationFont("://fonts/fonts/GreatVibes-Regular.ttf");
    if (fontId != -1) {
        fontFamily = QFontDatabase().applicationFontFamilies(fontId).at(0);
    } else if (!database.families().contains("Monotype Corsiva")) {
        fontFamily = "Segoe Script";
        QMessageBox::warning(this, "Font Warning", "Great Vibes and Monotype Corsiva not found, using Segoe Script");
    }

    titleLabel = new QLabel("游戏记录", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("QLabel { "
                              "font-family: '" + fontFamily + "'; "
                                             "font-size: 36px; font-weight: bold; "
                                             "color: #2c3e50; margin: 20px 0px; "
                                             "background: qlineargradient(x1:0, y1:0, x2:1, y2:1, "
                                             "stop:0 #4dabf7, stop:0.5 #339af0, stop:1 #1E90FF); "
                                             "border-radius: 10px; padding: 10px; }");

    // 难度选择和刷新按钮的水平布局
    QHBoxLayout *filterLayout = new QHBoxLayout();
    difficultyComboBox = new QComboBox(this);
    difficultyComboBox->addItems({"3x3", "4x4","5x5","三角形","3x3旋转"});  // 根据需求添加更多难度
    difficultyComboBox->setCurrentText("3x3");
    difficultyComboBox->setStyleSheet("QComboBox { font-size: 18px; padding: 5px; }");
    
    refreshButton = new QPushButton("刷新", this);
    refreshButton->setMinimumSize(100, 40);
    refreshButton->setStyleSheet("QPushButton { "
                                  "font-size: 16px; background-color: #3498db; color: white; "
                                  "border: none; border-radius: 8px; padding: 8px 16px; } "
                                  "QPushButton:hover { background-color: #2980b9; } "
                                  "QPushButton:pressed { background-color: #21618c; }");
    
    filterLayout->addWidget(difficultyComboBox);
    filterLayout->addSpacing(20);
    filterLayout->addWidget(refreshButton);
    filterLayout->addStretch();

    // 记录表格
    recordsTable = new QTableWidget(this);
    recordsTable->setColumnCount(7);
    recordsTable->setRowCount(5);
    recordsTable->setHorizontalHeaderLabels({"排名", "用户", "第一关(秒)", "第二关(秒)", "第三关(秒)", "总时间(秒)", "时间"});
    recordsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    recordsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    recordsTable->setSelectionMode(QAbstractItemView::NoSelection);
    recordsTable->setStyleSheet("QTableWidget { font-size: 16px; }");

    backButton = new QPushButton("返回", this);
    backButton->setMinimumSize(200, 50);
    backButton->setStyleSheet("QPushButton { "
                              "font-size: 18px; background-color: #e74c3c; color: white; "
                              "border: none; border-radius: 8px; padding: 10px 20px; } "
                              "QPushButton:hover { background-color: #c0392b; } "
                              "QPushButton:pressed { background-color: #a93226; }");

    mainLayout->addStretch();
    mainLayout->addWidget(titleLabel);
    mainLayout->addSpacing(20);
    mainLayout->addLayout(filterLayout);
    mainLayout->addSpacing(20);
    mainLayout->addWidget(recordsTable);
    mainLayout->addSpacing(20);
    mainLayout->addWidget(backButton, 0, Qt::AlignCenter);
    mainLayout->addStretch();

    setLayout(mainLayout);
}

void ChampionshipRecordWidget::setupConnections()
{
    connect(backButton, &QPushButton::clicked, this, &ChampionshipRecordWidget::onBackClicked);
    connect(difficultyComboBox, &QComboBox::currentTextChanged, this, &ChampionshipRecordWidget::onDifficultyChanged);
    connect(refreshButton, &QPushButton::clicked, this, &ChampionshipRecordWidget::onRefreshClicked);
}

void ChampionshipRecordWidget::onBackClicked()
{
    emit backToRecordMenu();
}

void ChampionshipRecordWidget::onDifficultyChanged(const QString &difficulty)
{
    loadTopRecordsFromCloud(difficulty);
}

void ChampionshipRecordWidget::loadTopRecordsFromCloud(const QString &difficulty)
{
    // 从云端查询记录
    cloudService->queryRecords(difficulty);
}

void ChampionshipRecordWidget::onRefreshClicked()
{
    // 刷新当前难度的排行榜
    QString currentDifficulty = difficultyComboBox->currentText();
    loadTopRecordsFromCloud(currentDifficulty);
}

void ChampionshipRecordWidget::loadTopRecords(const QString &difficulty)
{
    // 清空表格
    recordsTable->setRowCount(0);
    
    QSqlQuery query(db);
    query.prepare(R"(
        SELECT first_time, second_time, third_time, total_time, timestamp
        FROM championship_mode
        WHERE difficulty = :difficulty
        ORDER BY total_time ASC
        LIMIT 5
    )");
    query.bindValue(":difficulty", difficulty);

    if (!query.exec()) {
        qDebug() << "Query error:" << query.lastError().text();
        QMessageBox::warning(this, "查询错误", "无法加载记录！");
        return;
    }

    int row = 0;
    while (query.next()) {
        int first = query.value(0).toInt();
        int second = query.value(1).toInt();
        int third = query.value(2).toInt();
        int total = query.value(3).toInt();
        QString timestamp = query.value(4).toString();

        recordsTable->setItem(row, 0, new QTableWidgetItem(QString::number(row + 1)));
        recordsTable->setItem(row, 1, new QTableWidgetItem("-")); // 本地记录没有用户名
        recordsTable->setItem(row, 2, new QTableWidgetItem(QString::number(first)));
        recordsTable->setItem(row, 3, new QTableWidgetItem(QString::number(second)));
        recordsTable->setItem(row, 4, new QTableWidgetItem(QString::number(third)));
        recordsTable->setItem(row, 5, new QTableWidgetItem(QString::number(total)));
        recordsTable->setItem(row, 6, new QTableWidgetItem(timestamp));
        row++;
    }

    // 填充剩余行
    while (row < 5) {
        recordsTable->setItem(row, 0, new QTableWidgetItem(QString::number(row + 1)));
        recordsTable->setItem(row, 1, new QTableWidgetItem("-"));
        recordsTable->setItem(row, 2, new QTableWidgetItem("-"));
        recordsTable->setItem(row, 3, new QTableWidgetItem("-"));
        recordsTable->setItem(row, 4, new QTableWidgetItem("-"));
        recordsTable->setItem(row, 5, new QTableWidgetItem("-"));
        recordsTable->setItem(row, 6, new QTableWidgetItem("-"));
        row++;
    }
}
