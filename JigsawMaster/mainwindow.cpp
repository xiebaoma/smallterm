#include "mainwindow.h"
#include "mygradientlabel.h"
#include <QApplication>
#include <QFontDatabase>
#include <QFileDialog>
#include <QDebug>
#include <QEvent>
#include <QTimer>
#include <QGraphicsDropShadowEffect>
#include <QMessageBox>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QSoundEffect>
#include <QToolButton>
#include <QLabel>     // ADDED: For displaying the image
#include <QPixmap>    // ADDED: For loading the image

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , stackedWidget(nullptr)
    , mainPageWidget(nullptr)
    , titleLabel(nullptr)
    , startButton(nullptr)
    , PKButton(nullptr)
    , recordButton(nullptr)
    , customPuzzleButton(nullptr)
    , importButton(nullptr)
    , exitButton(nullptr)
    , puzzleCustomizationWidget(nullptr)
    , gameModeWidget(nullptr)
    , freeModeWidget(nullptr)
    , pkModeWidget(nullptr)
    , recordWidget(nullptr)
    , backgroundPlayer(nullptr)
    , audioOutput(nullptr)
    , clickSoundEffect(nullptr)
    , soundLoaded(false)
    , bgmToggleButton(nullptr)
    , bgmMuted(false)
{
    // 设置窗口属性
    setWindowTitle("拼图大师");
    setMinimumSize(800, 600);
    resize(900, 700);

    // 初始化中央部件和主布局
    QWidget *centralWidget = new QWidget(this);
    centralWidget->setStyleSheet("background-color: #feffff;");
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(40, 40, 40, 40);
    mainLayout->setSpacing(30);

    // 标题部件
    QWidget *titleWidget = new QWidget(centralWidget);
    titleWidget->setFixedHeight(100);
    titleWidget->setStyleSheet("background-color: transparent;");
    QHBoxLayout *titleLayout = new QHBoxLayout(titleWidget);
    titleLabel = new MyGradientLabel("拼图大师-试玩版", titleWidget);
    titleLabel->setFont(QFont("STXingkai", 48, QFont::Bold));
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("color: #FFD700; border-radius: 15px; padding: 15px;");
    QGraphicsDropShadowEffect *titleShadow = new QGraphicsDropShadowEffect;
    titleShadow->setBlurRadius(20);
    titleShadow->setColor(QColor(0, 0, 0, 160));
    titleShadow->setOffset(5, 5);
    titleLabel->setGraphicsEffect(titleShadow);
    titleLayout->addWidget(titleLabel);
    mainLayout->addWidget(titleWidget);

    // 底部部件：左侧按钮，右侧装饰
    QWidget *bottomWidget = new QWidget(centralWidget);
    bottomWidget->setStyleSheet("background-color: transparent;");
    QHBoxLayout *bottomLayout = new QHBoxLayout(bottomWidget);
    bottomLayout->setSpacing(30);

    // 左侧按钮区域
    QWidget *leftWidget = new QWidget(bottomWidget);
    leftWidget->setFixedWidth(300);
    leftWidget->setStyleSheet("background-color: transparent;");
    QVBoxLayout *leftLayout = new QVBoxLayout(leftWidget);
    QFormLayout *formLayout = new QFormLayout();
    formLayout->setSpacing(10);

    // 创建按钮并设置特效的辅助函数
    auto setupButtonWithEffects = [this](const QString &text, const QString &gradient) -> QPushButton* {
        QPushButton *button = new QPushButton(QString("—   %1   —").arg(text));
        button->setStyleSheet(QString(
                                  "QPushButton {"
                                  "  background: %1;"
                                  "  color: white;"
                                  "  border: 1px solid rgba(0,0,0,0.1);"
                                  "  border-radius: 5px;"
                                  "  padding: 18px;"
                                  "  font: 18px 'Arial';"
                                  "}"
                                  "QPushButton:hover {" // 悬停时的颜色变化
                                  "  background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #2980b9, stop:1 #21618c);"
                                  "}"
                                  "QPushButton:pressed {" // 按下时的颜色变化
                                  "  background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #21618c, stop:1 #1a4d73);"
                                  "}").arg(gradient));

        QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(button);
        shadow->setColor(QColor(0, 0, 0, 80));
        shadow->setBlurRadius(10);
        shadow->setOffset(0, 4);
        button->setGraphicsEffect(shadow);
        button->installEventFilter(this);

        connect(button, &QPushButton::pressed, this, [=]() {
            shadow->setOffset(0, 1);
            shadow->setColor(QColor(0, 0, 0, 50));
        });

        connect(button, &QPushButton::released, this, [=]() {
            shadow->setOffset(0, 6);
            shadow->setColor(QColor(0, 0, 0, 120));
        });

        return button;
    };

    // 创建按钮
    startButton = setupButtonWithEffects("开始游戏", "qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #2ecc71, stop:1 #27ae60)");
    PKButton = setupButtonWithEffects("对战模式", "qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #3498db, stop:1 #2980b9)");
    recordButton = setupButtonWithEffects("记录", "qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #f39c12, stop:1 #e67e22)");
    customPuzzleButton = setupButtonWithEffects("自定义拼图", "qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #9b59b6, stop:1 #8e44ad)");
    importButton = setupButtonWithEffects("导入本地音频", "qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #3498db, stop:1 #2980b9)");
    exitButton = setupButtonWithEffects("退出游戏", "qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #e74c3c, stop:1 #c0392b)");

    formLayout->addRow(startButton);
    formLayout->addRow(PKButton);
    formLayout->addRow(recordButton);
    formLayout->addRow(customPuzzleButton);
    formLayout->addRow(importButton);
    formLayout->addRow(exitButton);

    leftLayout->addLayout(formLayout);
    leftLayout->addStretch();
    bottomLayout->addWidget(leftWidget);

    // 右侧装饰区：包含BGM开关和装饰图片
    QWidget *rightWidget = new QWidget(bottomWidget);
    rightWidget->setStyleSheet("background-color: transparent;");
    rightWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    QVBoxLayout *rightLayout = new QVBoxLayout(rightWidget);

    // BGM 开关，水平对齐到右边
    QWidget* bgmContainer = new QWidget();
    QHBoxLayout* bgmLayout = new QHBoxLayout(bgmContainer);
    bgmLayout->setContentsMargins(0,0,20,0);
    bgmLayout->addStretch(); // 添加弹簧，将按钮推到右侧
    bgmToggleButton = new QToolButton();
    bgmToggleButton->setText("BGM: ON");
    bgmToggleButton->setStyleSheet(
        "QToolButton { background-color: rgba(0, 0, 0, 50); color: white; border: 1px solid rgba(255, 255, 255, 100); border-radius: 5px; padding: 8px 16px; font: 14px 'Arial'; }"
        "QToolButton:hover { background-color: rgba(0, 0, 0, 80); }"
        "QToolButton:pressed { background-color: rgba(0, 0, 0, 120); }"
        );
    bgmLayout->addWidget(bgmToggleButton);


    // 添加装饰图片
    QLabel *decorationLabel = new QLabel(rightWidget);
    QPixmap decorationPixmap("://images/images/decoration.jpg");
    if(decorationPixmap.isNull()){
        qDebug() << "装饰图片加载失败! 请检查资源路径: ':/images/decoration.jpg'";
        decorationLabel->setText("Image not found");
        decorationLabel->setStyleSheet("color: red;");
    } else {
        decorationLabel->setPixmap(decorationPixmap);
    }
    decorationLabel->setScaledContents(true); // 让图片自适应QLabel大小
    decorationLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding); // 允许缩放
    decorationLabel->setAlignment(Qt::AlignCenter);

    rightLayout->addWidget(decorationLabel, 1);
    // 第二个参数'1'表示此控件将填充所有可用垂直空间
    rightLayout->addWidget(bgmContainer);

    bottomLayout->addWidget(rightWidget);
    mainLayout->addWidget(bottomWidget);

    // 初始化堆叠窗口
    stackedWidget = new QStackedWidget(this);
    mainPageWidget = centralWidget;
    puzzleCustomizationWidget = new PuzzleCustomizationWidget(this);
    gameModeWidget = new GameModeWidget(this);
    freeModeWidget = new FreeModeWidget(this);
    pkModeWidget = new PKModeWidget(this);
    recordWidget = new RecordWidget(this);

    stackedWidget->addWidget(mainPageWidget);
    stackedWidget->addWidget(puzzleCustomizationWidget);
    stackedWidget->addWidget(gameModeWidget);
    stackedWidget->addWidget(freeModeWidget);
    stackedWidget->addWidget(pkModeWidget);
    stackedWidget->addWidget(recordWidget);
    setCentralWidget(stackedWidget);

    // 初始化背景音乐
    backgroundPlayer = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    backgroundPlayer->setAudioOutput(audioOutput);
    audioOutput->setVolume(0.5);
    backgroundPlayer->setSource(QUrl("qrc:/backgroundmusic/backgroundmusic/OP.mp3"));
    backgroundPlayer->setLoops(QMediaPlayer::Infinite);
    backgroundPlayer->play();

    // 初始化点击音效
    clickSoundEffect = new QSoundEffect(this);
    clickSoundEffect->setSource(QUrl("qrc:/backgroundmusic/backgroundmusic/click.wav"));
    clickSoundEffect->setVolume(0.7);
    connect(clickSoundEffect, &QSoundEffect::statusChanged, this, [=]() {
        soundLoaded = (clickSoundEffect->status() == QSoundEffect::Ready);
    });
    QTimer::singleShot(100, clickSoundEffect, [=](){ clickSoundEffect->play(); clickSoundEffect->stop(); });

    // 连接信号
    setupConnections();
}

MainWindow::~MainWindow() {}

void MainWindow::setupConnections()
{
    // 页面切换信号
    connect(startButton, &QPushButton::clicked, this, &MainWindow::onStartGameClicked);
    connect(PKButton, &QPushButton::clicked, this, &MainWindow::onPKModeClicked);
    connect(recordButton, &QPushButton::clicked, this, &MainWindow::onRecordClicked);
    connect(customPuzzleButton, &QPushButton::clicked, this, &MainWindow::onCustomPuzzleButtonClicked);
    connect(importButton, &QPushButton::clicked, this, &MainWindow::importLocalAudio);
    connect(exitButton, &QPushButton::clicked, this, &MainWindow::onExitButtonClicked);

    // 为所有按钮连接音效
    connect(startButton, &QPushButton::clicked, this, &MainWindow::playClickSound);
    connect(PKButton, &QPushButton::clicked, this, &MainWindow::playClickSound);
    connect(recordButton, &QPushButton::clicked, this, &MainWindow::playClickSound);
    connect(customPuzzleButton, &QPushButton::clicked, this, &MainWindow::playClickSound);
    connect(importButton, &QPushButton::clicked, this, &MainWindow::playClickSound);
    connect(exitButton, &QPushButton::clicked, this, &MainWindow::playClickSound);

    // BGM开关信号
    connect(bgmToggleButton, &QToolButton::clicked, this, &MainWindow::onBgmToggleClicked);

    // 返回主页信号
    connect(puzzleCustomizationWidget, &PuzzleCustomizationWidget::backToMainRequested, this, &MainWindow::onBackToMainPage);
    connect(gameModeWidget, &GameModeWidget::backToMainRequested, this, &MainWindow::onBackToMainPage);
    connect(gameModeWidget, &GameModeWidget::freeModeRequested, this, &MainWindow::onFreeModeRequested);
    connect(freeModeWidget, &FreeModeWidget::backToMainRequested, this, &MainWindow::onBackToMainPage);
    connect(pkModeWidget, &PKModeWidget::backToMainRequested, this, &MainWindow::onBackToMainPage);
    connect(recordWidget, &RecordWidget::backToMainRequested, this, &MainWindow::onBackToMainPage);
}

bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (qobject_cast<QPushButton*>(obj)) {
        auto *button = static_cast<QPushButton*>(obj);
        auto *effect = qobject_cast<QGraphicsDropShadowEffect*>(button->graphicsEffect());

        if (!effect) return QMainWindow::eventFilter(obj, event);

        if (event->type() == QEvent::Enter) {
            effect->setOffset(0, 6);
            effect->setColor(QColor(0, 0, 0, 120));
            effect->setBlurRadius(15);
            return true;
        }
        if (event->type() == QEvent::Leave) {
            effect->setOffset(0, 4);
            effect->setColor(QColor(0, 0, 0, 80));
            effect->setBlurRadius(10);
            return true;
        }
    }
    return QMainWindow::eventFilter(obj, event);
}

void MainWindow::playClickSound()
{
    if (soundLoaded && !clickSoundEffect->isPlaying()) {
        clickSoundEffect->play();
    }
}

void MainWindow::onStartGameClicked() { stackedWidget->setCurrentWidget(gameModeWidget); }
void MainWindow::onFreeModeRequested() { stackedWidget->setCurrentWidget(freeModeWidget); }
void MainWindow::onPKModeClicked() { stackedWidget->setCurrentWidget(pkModeWidget); }
void MainWindow::onRecordClicked() { stackedWidget->setCurrentWidget(recordWidget); }
void MainWindow::onCustomPuzzleButtonClicked() { stackedWidget->setCurrentWidget(puzzleCustomizationWidget); }
void MainWindow::onBackToMainPage() { stackedWidget->setCurrentWidget(mainPageWidget); }

void MainWindow::onExitButtonClicked()
{
    if (QMessageBox::question(this, "确认退出", "你确定要退出拼图大师吗？", QMessageBox::Yes | QMessageBox::No, QMessageBox::No) == QMessageBox::Yes) {
        QApplication::quit();
    }
}

void MainWindow::onBgmToggleClicked()
{
    bgmMuted = !bgmMuted;
    audioOutput->setMuted(bgmMuted);
    bgmToggleButton->setText(bgmMuted ? "BGM: OFF" : "BGM: ON");
}

void MainWindow::importLocalAudio()
{
    QString filePath = QFileDialog::getOpenFileName(this, "选择音频文件", "", "音频文件 (*.mp3 *.wav)");
    if (!filePath.isEmpty()) {
        backgroundPlayer->setSource(QUrl::fromLocalFile(filePath));
        backgroundPlayer->play();
        audioOutput->setMuted(bgmMuted);
    }
}

