#include "mainwindow.h"

#include <QApplication>
#include <QFontDatabase>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , stackedWidget(nullptr)
    , mainPageWidget(nullptr)
    , titleLabel(nullptr)
    , startButton(nullptr)
    , PKButton(nullptr)
    , recordButton(nullptr)
    , customPuzzleButton(nullptr)
    , exitButton(nullptr)
    , puzzleCustomizationWidget(nullptr)
    , gameModeWidget(nullptr)
    , freeModeWidget(nullptr)
    , pkModeWidget(nullptr)
    , recordWidget(nullptr)
{
    setupUI();
    setupConnections();

    // 设置窗口属性
    setWindowTitle("拼图大师");
    setMinimumSize(800, 600);
    resize(900, 700);
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    // 创建堆叠窗口，用于页面切换
    stackedWidget = new QStackedWidget(this);
    setCentralWidget(stackedWidget);

    setupMainPage();

    // 创建拼图自定义页面
    puzzleCustomizationWidget = new PuzzleCustomizationWidget(this);
    gameModeWidget = new GameModeWidget(this);
    freeModeWidget = new FreeModeWidget(this);
    pkModeWidget = new PKModeWidget(this);
    recordWidget = new RecordWidget(this);

    // 添加页面到堆叠窗口
    stackedWidget->addWidget(mainPageWidget);
    stackedWidget->addWidget(puzzleCustomizationWidget);
    stackedWidget->addWidget(gameModeWidget);
    stackedWidget->addWidget(freeModeWidget);
    stackedWidget->addWidget(pkModeWidget);
    stackedWidget->addWidget(recordWidget);

    // 默认显示主页面
    stackedWidget->setCurrentWidget(mainPageWidget);
}

void MainWindow::setupMainPage()
{
    // 创建主页面
    mainPageWidget = new QWidget();

    // 创建标题
    titleLabel = new QLabel("拼图大师", mainPageWidget);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("QLabel { "
                              "font-size: 36px; "
                              "font-weight: bold; "
                              "color: #2c3e50; "
                              "margin: 20px 0px; "
                              "}");
    // 开始游戏
    startButton = new QPushButton("开始游戏", mainPageWidget);
    startButton->setMinimumSize(200, 50);
    startButton->setStyleSheet("QPushButton { "
                                      "font-size: 18px; "
                                      "background-color: #2ecc71; "
                                      "color: white; "
                                      "border: none; "
                                      "border-radius: 8px; "
                                      "padding: 10px 20px; "
                                      "} "
                                      "QPushButton:hover { "
                                      "background-color: #27ae60; "
                                      "} "
                                      "QPushButton:pressed { "
                                      "background-color: #1e8449; "
                                      "}");

    //对战模式
    PKButton = new QPushButton("对战模式", mainPageWidget);
    PKButton->setMinimumSize(200, 50);
    PKButton->setStyleSheet("QPushButton { "
                            "font-size: 18px; "
                            "background-color: #3498db; "
                            "color: white; "
                            "border: none; "
                            "border-radius: 8px; "
                            "padding: 10px 20px; "
                            "} "
                            "QPushButton:hover { "
                            "background-color: #2980b9; "
                            "} "
                            "QPushButton:pressed { "
                            "background-color: #21618c; "
                            "}");

    //记录
    recordButton = new QPushButton("记录", mainPageWidget);
    recordButton->setMinimumSize(200, 50);
    recordButton->setStyleSheet("QPushButton { "
                                "font-size: 18px; "
                                "background-color: #f39c12; "
                                "color: white; "
                                "border: none; "
                                "border-radius: 8px; "
                                "padding: 10px 20px; "
                                "} "
                                "QPushButton:hover { "
                                "background-color: #e67e22; "
                                "} "
                                "QPushButton:pressed { "
                                "background-color: #d35400; "
                                "}");

    // 创建自定义拼图按钮
    customPuzzleButton = new QPushButton("自定义拼图", mainPageWidget);
    customPuzzleButton->setMinimumSize(200, 50);
    customPuzzleButton->setStyleSheet("QPushButton { "
                                      "font-size: 18px; "
                                      "background-color: #9b59b6; "
                                      "color: white; "
                                      "border: none; "
                                      "border-radius: 8px; "
                                      "padding: 10px 20px; "
                                      "} "
                                      "QPushButton:hover { "
                                      "background-color: #8e44ad; "
                                      "} "
                                      "QPushButton:pressed { "
                                      "background-color: #71368a; "
                                      "}");

    // 创建退出按钮
    exitButton = new QPushButton("退出游戏", mainPageWidget);
    exitButton->setMinimumSize(200, 50);
    exitButton->setStyleSheet("QPushButton { "
                              "font-size: 18px; "
                              "background-color: #e74c3c; "
                              "color: white; "
                              "border: none; "
                              "border-radius: 8px; "
                              "padding: 10px 20px; "
                              "} "
                              "QPushButton:hover { "
                              "background-color: #c0392b; "
                              "} "
                              "QPushButton:pressed { "
                              "background-color: #a93226; "
                              "}");
    // 创建布局
    QVBoxLayout *mainLayout = new QVBoxLayout(mainPageWidget);

    // 添加顶部间距
    mainLayout->addStretch();

    // 添加标题
    mainLayout->addWidget(titleLabel);
    mainLayout->addSpacing(50);

    // 创建按钮水平居中的布局
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();

    // 按钮垂直排列
    QVBoxLayout *buttonVerticalLayout = new QVBoxLayout();
    buttonVerticalLayout->addWidget(startButton);
    buttonVerticalLayout->addSpacing(20);
    buttonVerticalLayout->addWidget(PKButton);
    buttonVerticalLayout->addSpacing(20);
    buttonVerticalLayout->addWidget(recordButton);
    buttonVerticalLayout->addSpacing(20);
    buttonVerticalLayout->addWidget(customPuzzleButton);
    buttonVerticalLayout->addSpacing(20);
    buttonVerticalLayout->addWidget(exitButton);
    buttonVerticalLayout->setSpacing(20);

    buttonLayout->addLayout(buttonVerticalLayout);
    buttonLayout->addStretch();

    mainLayout->addLayout(buttonLayout);

    // 添加底部间距
    mainLayout->addStretch();

    mainPageWidget->setLayout(mainLayout);
}

void MainWindow::setupConnections()
{
    // 连接按钮信号到槽函数

    connect(startButton, &QPushButton::clicked, this, &MainWindow::onStartGameClicked);
    connect(PKButton, &QPushButton::clicked, this, &MainWindow::onPKModeClicked);
    connect(recordButton, &QPushButton::clicked, this, &MainWindow::onRecordClicked);
    connect(exitButton, &QPushButton::clicked, this, &MainWindow::onExitButtonClicked);
    connect(customPuzzleButton, &QPushButton::clicked, this, &MainWindow::onCustomPuzzleButtonClicked);
    connect(puzzleCustomizationWidget, &PuzzleCustomizationWidget::backToMainRequested, this, &MainWindow::onBackToMainPage);
    connect(gameModeWidget, &GameModeWidget::backToMainRequested, this, &MainWindow::onBackToMainPage);
    connect(gameModeWidget, &GameModeWidget::freeModeRequested, this, &MainWindow::onFreeModeRequested);
    // Future: connect(gameModeWidget, &GameModeWidget::challengeModeRequested, this, &MainWindow::onChallengeModeRequested);
    connect(freeModeWidget, &FreeModeWidget::backToMainRequested, this, &MainWindow::onBackToMainPage);
    connect(pkModeWidget, &PKModeWidget::backToMainRequested, this, &MainWindow::onBackToMainPage);
    connect(recordWidget, &RecordWidget::backToMainRequested, this, &MainWindow::onBackToMainPage);
}

void MainWindow::onExitButtonClicked()
{
    // 显示确认退出对话框
    QMessageBox::StandardButton reply = QMessageBox::question(this,
                                                              "确认退出",
                                                              "你确定要退出拼图大师吗？",
                                                              QMessageBox::Yes | QMessageBox::No,
                                                              QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        QApplication::quit();
    }
}

void MainWindow::onStartGameClicked()
{

    stackedWidget->setCurrentWidget(gameModeWidget);
}
void MainWindow::onFreeModeRequested()
{
    stackedWidget->setCurrentWidget(freeModeWidget);
}
void MainWindow::onPKModeClicked()
{

    stackedWidget->setCurrentWidget(pkModeWidget);
}

void MainWindow::onRecordClicked()
{

    stackedWidget->setCurrentWidget(recordWidget);
}

void MainWindow::onCustomPuzzleButtonClicked()
{
    // 切换到拼图自定义页面
    stackedWidget->setCurrentWidget(puzzleCustomizationWidget);
}

<<<<<<< HEAD
=======


>>>>>>> localdatabase
void MainWindow::onBackToMainPage()
{
    // 切换回主页面
    stackedWidget->setCurrentWidget(mainPageWidget);
}
