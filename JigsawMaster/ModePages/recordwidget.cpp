#include "recordwidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>

RecordWidget::RecordWidget(QWidget *parent)
    : QWidget(parent)
    , internalStackedWidget(nullptr)
    , menuPage(nullptr)
    , freedomWidget(nullptr)
    , championshipWidget(nullptr)
{
    setupUI();
}

RecordWidget::~RecordWidget()
{
}

void RecordWidget::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    internalStackedWidget = new QStackedWidget(this);

    // Create menu page
    menuPage = new QWidget();
    QVBoxLayout *menuLayout = new QVBoxLayout(menuPage);

    QLabel *titleLabel = new QLabel("游戏记录", menuPage);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("QLabel { font-size: 36px; font-weight: bold; color: #2c3e50; margin: 20px 0px; }");

    QPushButton *freedomButton = new QPushButton("查看自由模式记录", menuPage);
    freedomButton->setMinimumSize(300, 50);
    freedomButton->setStyleSheet("QPushButton { font-size: 18px; background-color: #3498db; color: white; border: none; border-radius: 8px; padding: 10px 20px; } QPushButton:hover { background-color: #2980b9; } QPushButton:pressed { background-color: #21618c; }");
    connect(freedomButton, &QPushButton::clicked, this, &RecordWidget::showFreedomRecords);

    QPushButton *championshipButton = new QPushButton("查看比赛模式记录", menuPage);
    championshipButton->setMinimumSize(300, 50);
    championshipButton->setStyleSheet("QPushButton { font-size: 18px; background-color: #2ecc71; color: white; border: none; border-radius: 8px; padding: 10px 20px; } QPushButton:hover { background-color: #27ae60; } QPushButton:pressed { background-color: #1e8449; }");
    connect(championshipButton, &QPushButton::clicked, this, &RecordWidget::showChampionshipRecords);

    QPushButton *backButton = new QPushButton("返回主页面", menuPage);
    backButton->setMinimumSize(300, 50);
    backButton->setStyleSheet("QPushButton { font-size: 18px; background-color: #e74c3c; color: white; border: none; border-radius: 8px; padding: 10px 20px; } QPushButton:hover { background-color: #c0392b; } QPushButton:pressed { background-color: #a93226; }");
    connect(backButton, &QPushButton::clicked, this, [this]() { emit backToMainRequested(); });

    menuLayout->addStretch();
    menuLayout->addWidget(titleLabel, 0, Qt::AlignCenter);
    menuLayout->addSpacing(50);
    menuLayout->addWidget(freedomButton, 0, Qt::AlignCenter);
    menuLayout->addSpacing(20);
    menuLayout->addWidget(championshipButton, 0, Qt::AlignCenter);
    menuLayout->addSpacing(20);
    menuLayout->addWidget(backButton, 0, Qt::AlignCenter);
    menuLayout->addStretch();

    menuPage->setLayout(menuLayout);

    freedomWidget = new FreedomRecordWidget(this);
    championshipWidget = new ChampionshipRecordWidget(this);

    connect(freedomWidget, &FreedomRecordWidget::backToRecordMenu, this, &RecordWidget::onBackToRecordMenu);
    connect(championshipWidget, &ChampionshipRecordWidget::backToRecordMenu, this, &RecordWidget::onBackToRecordMenu);

    internalStackedWidget->addWidget(menuPage);
    internalStackedWidget->addWidget(freedomWidget);
    internalStackedWidget->addWidget(championshipWidget);

    mainLayout->addWidget(internalStackedWidget);
    setLayout(mainLayout);

    internalStackedWidget->setCurrentWidget(menuPage);
}

void RecordWidget::showFreedomRecords()
{
    internalStackedWidget->setCurrentWidget(freedomWidget);
}

void RecordWidget::showChampionshipRecords()
{
    internalStackedWidget->setCurrentWidget(championshipWidget);
}

void RecordWidget::onBackToRecordMenu()
{
    internalStackedWidget->setCurrentWidget(menuPage);
}
