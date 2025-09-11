
#include "challengemode.h"
#include "ui_challengemode.h"
#include "./JigsawPages/jigsaw33.h"
#include "./JigsawPages/jigsaw44.h"
#include "./JigsawPages/jigsaw55.h"
#include "./JigsawPages/jigsaw33rotate.h"
#include "./JigsawPages/jigsawtriangle.h"
#include "./ModePages/storymode.h"
#include <QStackedWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPropertyAnimation>
#include <QDebug>
#include "ModePages/bossbattlecontroller.h"
#include "ModePages/progressmanager.h"

ChallengeMode::ChallengeMode(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ChallengeMode)
{

    ui->setupUi(this);

    // 设置窗口标题
    this->setWindowTitle("闯关模式");
    loadProgress();
    auto tryOpenLevel = [this](int level){
        if (levelOpen) return;             // 已经有窗口打开，禁止再开
        if (level > unlockedLevelCount) return; // 未解锁禁止
        levelOpen = true;
        StoryMode* story = new StoryMode(level, this);
        connect(story, &StoryMode::storyCompleted, this, [=](int chapterNumber){
            onChapterCompleted(chapterNumber);
        });
        // 注意：不在剧情窗口关闭时恢复按钮，等待拼图窗口关闭后再恢复
        story->show();
        updateButtons();
    };
    connect(ui->Choose01,&QPushButton::clicked,[=](){ tryOpenLevel(1); });
    connect(ui->Choose02,&QPushButton::clicked,[=](){ tryOpenLevel(2); });
    connect(ui->Choose03,&QPushButton::clicked,[=](){ tryOpenLevel(3); });
    connect(ui->Choose04,&QPushButton::clicked,[=](){ tryOpenLevel(4); });
    connect(ui->Choose05,&QPushButton::clicked,[=](){ tryOpenLevel(5); });

    QStackedWidget* stackedWidget = new QStackedWidget(this);
    setCentralWidget(stackedWidget);

    QWidget* selectionPage = new QWidget();
    QVBoxLayout* selectionLayout = new QVBoxLayout(selectionPage);

    QWidget* buttonContainer = new QWidget();
    QHBoxLayout* buttonLayout = new QHBoxLayout(buttonContainer);

    ui->Choose01->setMaximumWidth(200);
    ui->Choose02->setMaximumWidth(200);
    ui->Choose03->setMaximumWidth(200);
    ui->Choose04->setMaximumWidth(200);
    ui->Choose05->setMaximumWidth(200);

   //设置按钮的点击和悬停效果
    QString buttonStyle = R"(
    QPushButton {
        padding: 20px;
        border: 2px solid #2c3e50;
        border-radius: 8px;
        background-color: #3498db;
        color: white;
        font-weight: bold;
        font-size: 16px;
    }
    QPushButton:hover {
        background-color: #2980b9;
        border: 2px solid #1a2530;
    }
    QPushButton:pressed {
        background-color: #2471a3;
        border: 2px solid #0d1a26;
        padding: 22px;
    }
    )";
    ui->Choose01->setStyleSheet(buttonStyle);
    ui->Choose02->setStyleSheet(buttonStyle);
    ui->Choose03->setStyleSheet(buttonStyle);
    ui->Choose04->setStyleSheet(buttonStyle);
    ui->Choose05->setStyleSheet(buttonStyle);


    buttonLayout->addWidget(ui->Choose01);
    buttonLayout->addWidget(ui->Choose02);
    buttonLayout->addWidget(ui->Choose03);
    buttonLayout->addWidget(ui->Choose04);
    buttonLayout->addWidget(ui->Choose05);

    // 设置按钮的间距
    buttonLayout->setSpacing(20);

    selectionLayout->addStretch();
    selectionLayout->addWidget(buttonContainer, 0, Qt::AlignHCenter);

    // 右下角重置进度按钮
    QWidget* resetContainer = new QWidget();
    QHBoxLayout* resetLayout = new QHBoxLayout(resetContainer);
    resetLayout->setContentsMargins(0, 0, 0, 0);
    resetLayout->addStretch();
    QPushButton* resetButton = new QPushButton("重置进度", resetContainer);
    resetButton->setFixedSize(110, 36);
    resetButton->setStyleSheet(R"(
        QPushButton {
            padding: 6px 10px;
            border: 1px solid #c0392b;
            border-radius: 6px;
            background-color: #e74c3c;
            color: #ffffff;
            font-weight: bold;
        }
        QPushButton:hover { background-color: #cf3e2e; }
        QPushButton:pressed { background-color: #b83224; }
    )");
    resetLayout->addWidget(resetButton, 0, Qt::AlignRight);
    selectionLayout->addWidget(resetContainer, 0, Qt::AlignRight);
    selectionLayout->addStretch();

    connect(resetButton, &QPushButton::clicked, this, [this]() {
        if (QMessageBox::question(this, "确认", "确定要重置闯关进度吗？") == QMessageBox::Yes) {
            resetProgress();
        }
    });

    stackedWidget->addWidget(selectionPage);

    // 为按钮添加点击效果
    auto addClickAnimation = [](QPushButton* button) {
        // 按下时缩小
        QPropertyAnimation* scaleDown = new QPropertyAnimation(button, "geometry");
        scaleDown->setDuration(100);
        scaleDown->setEasingCurve(QEasingCurve::OutQuad);

        // 松开时恢复
        QPropertyAnimation* scaleUp = new QPropertyAnimation(button, "geometry");
        scaleUp->setDuration(100);
        scaleUp->setEasingCurve(QEasingCurve::OutQuad);

        // 连接按下
        QObject::connect(button, &QPushButton::pressed, [=]() {
            QRect origGeom = button->geometry();
            scaleDown->setStartValue(origGeom);
            scaleDown->setEndValue(QRect(origGeom.x() + 2, origGeom.y() + 2,
                                         origGeom.width() - 4, origGeom.height() - 4));
            scaleDown->start();
        });

        // 连接松开
        QObject::connect(button, &QPushButton::released, [=]() {
            QRect origGeom = button->geometry();
            scaleUp->setStartValue(origGeom);
            scaleUp->setEndValue(QRect(origGeom.x() - 2, origGeom.y() - 2,
                                       origGeom.width() + 4, origGeom.height() + 4));
            scaleUp->start();
        });
    };

    // 为选择关卡页面的按钮添加动画
    addClickAnimation(ui->Choose01);
    addClickAnimation(ui->Choose02);
    addClickAnimation(ui->Choose03);
    addClickAnimation(ui->Choose04);
    addClickAnimation(ui->Choose05);

/*
    // 连接按钮点击，切换到对应的页面，增加关卡只要复制这个并改变对应名字就好
    connect(ui->Choose01, &QPushButton::clicked, [=](){
        Jigsaw33* jigsaw33 = new Jigsaw33("://images/images/star.jpg", this);
        stackedWidget->addWidget(jigsaw33);
        stackedWidget->setCurrentWidget(jigsaw33);

        // 添加返回按钮
        QPushButton* backButton = new QPushButton("返回", jigsaw33);
        backButton->setGeometry(593, 530, 135, 45);
        backButton->setStyleSheet(R"(
            QPushButton {
                background-color: #ffffff;
                color: #000000;
                border: 2px solid #000000;
                padding: 5px;
                font-weight: bold;
                border-radius: 5px;
            }
            QPushButton:hover {
                background-color: #f0f0f0;
                border: 2px solid #333;
            }
            QPushButton:pressed {
                background-color: #d0d0d0;
                border: 2px solid #111;
            }
        )");
        backButton->raise();
        backButton->setVisible(true);
        qDebug() << "Back button created, visible:" << backButton->isVisible() << ", position:" << backButton->pos();

        // 为返回按钮添加动画
        addClickAnimation(backButton);

        connect(backButton, &QPushButton::clicked, [=](){
            stackedWidget->setCurrentWidget(selectionPage);
            stackedWidget->removeWidget(jigsaw33);
            jigsaw33->deleteLater();
        });
    });

    connect(ui->Choose02, &QPushButton::clicked, [=](){
        Jigsaw33* jigsaw33 = new Jigsaw33("://images/images/wallpiece.jpg", this);
        stackedWidget->addWidget(jigsaw33);
        stackedWidget->setCurrentWidget(jigsaw33);

        QPushButton* backButton = new QPushButton("返回", jigsaw33);
        backButton->setGeometry(593, 530, 135, 45);
        backButton->setStyleSheet(R"(
            QPushButton {
                background-color: #ffffff;
                color: #000000;
                border: 2px solid #000000;
                padding: 5px;
                font-weight: bold;
                border-radius: 5px;
            }
            QPushButton:hover {
                background-color: #f0f0f0;
                border: 2px solid #333;
            }
            QPushButton:pressed {
                background-color: #d0d0d0;
                border: 2px solid #111;
            }
        )");
        backButton->raise();
        backButton->setVisible(true);
        qDebug() << "Back button created, visible:" << backButton->isVisible() << ", position:" << backButton->pos();

        addClickAnimation(backButton);

        connect(backButton, &QPushButton::clicked, [=](){
            stackedWidget->setCurrentWidget(selectionPage);
            stackedWidget->removeWidget(jigsaw33);
            jigsaw33->deleteLater();
        });
    });

    connect(ui->Choose03, &QPushButton::clicked, [=](){
        Jigsaw33* jigsaw33 = new Jigsaw33("://images/images/youth.jpg", this);
        stackedWidget->addWidget(jigsaw33);
        stackedWidget->setCurrentWidget(jigsaw33);

        QPushButton* backButton = new QPushButton("返回", jigsaw33);
        backButton->setGeometry(593, 530, 135, 45);
        backButton->setStyleSheet(R"(
            QPushButton {
                background-color: #ffffff;
                color: #000000;
                border: 2px solid #000000;
                padding: 5px;
                font-weight: bold;
                border-radius: 5px;
            }
            QPushButton:hover {
                background-color: #f0f0f0;
                border: 2px solid #333;
            }
            QPushButton:pressed {
                background-color: #d0d0d0;
                border: 2px solid #111;
            }
        )");
        backButton->raise();
        backButton->setVisible(true);
        qDebug() << "Back button created, visible:" << backButton->isVisible() << ", position:" << backButton->pos();

        addClickAnimation(backButton);

        connect(backButton, &QPushButton::clicked, [=](){
            stackedWidget->setCurrentWidget(selectionPage);
            stackedWidget->removeWidget(jigsaw33);
            jigsaw33->deleteLater();
        });
    });
*/
    stackedWidget->setCurrentWidget(selectionPage);

    // 初始化按钮可用性
    updateButtons();
}

ChallengeMode::~ChallengeMode()
{
    delete ui;
}

void ChallengeMode::onChapterCompleted(int chapterNumber)
{
    qDebug() << "章节完成，章节号:" << chapterNumber;
    // 根据章节号跳转到对应的拼图（完成后再解锁下一关）
    switch (chapterNumber) {
        case 1:
            {
                Jigsaw33* jigsaw33 = new Jigsaw33(":/images/challenge/school.jpg");
                jigsaw33->setAttribute(Qt::WA_DeleteOnClose);
                // 完成时解锁下一关
                connect(jigsaw33, &Jigsaw33::sendTime, this, [this](QString){
                    if (unlockedLevelCount < 5) unlockedLevelCount = 2;
                    saveProgress();
                    updateButtons();
                });
                // 关闭时恢复按钮（无论是否完成）
                connect(jigsaw33, &QObject::destroyed, this, [this](){
                    levelOpen = false;
                    updateButtons();
                });
                jigsaw33->show();
            }
            break;
        case 2:
            {
                Jigsaw33Rotate* jigsaw33rot = new Jigsaw33Rotate(":/images/challenge/dragon.png");
                jigsaw33rot->setAttribute(Qt::WA_DeleteOnClose);
                connect(jigsaw33rot, &Jigsaw33Rotate::sendTime, this, [this](QString){
                    if (unlockedLevelCount < 5) unlockedLevelCount = 3;
                    saveProgress();
                    updateButtons();
                });
                connect(jigsaw33rot, &QObject::destroyed, this, [this](){
                    levelOpen = false;
                    updateButtons();
                });
                jigsaw33rot->show();
            }
            break;
        case 3:
            {
                Jigsaw44* jigsaw44 = new Jigsaw44(":/images/challenge/sheeptuo.jpg");
                jigsaw44->setAttribute(Qt::WA_DeleteOnClose);
                connect(jigsaw44, &Jigsaw44::sendTime, this, [this](QString){
                    if (unlockedLevelCount < 5) unlockedLevelCount = 4;
                    saveProgress();
                    updateButtons();
                });
                connect(jigsaw44, &QObject::destroyed, this, [this](){
                    levelOpen = false;
                    updateButtons();
                });
                jigsaw44->show();
            }
            break;
        case 4:
            {
                JigsawTriangle* jigsaw33tr = new JigsawTriangle(":/images/challenge/door.jpg");
                jigsaw33tr->setAttribute(Qt::WA_DeleteOnClose);
                connect(jigsaw33tr, &JigsawTriangle::sendTime, this, [this](QString){
                    if (unlockedLevelCount < 5) unlockedLevelCount = 5;
                    saveProgress();
                    updateButtons();
                });
                connect(jigsaw33tr, &QObject::destroyed, this, [this](){
                    levelOpen = false;
                    updateButtons();
                });
                jigsaw33tr->show();
            }
            break;
        case 5:
            {
                // 启动 Boss 战控制器
                BossBattleController *controller = new BossBattleController(this);
                levelOpen = true;
                connect(controller, &BossBattleController::battleWon, this, [this, controller]() {
                    QMessageBox::information(this, "提示", "第五关通关成功！");
                    levelOpen = false;
                    controller->deleteLater();
                    updateButtons();
                });
                connect(controller, &BossBattleController::battleLost, this, [this, controller]() {
                    levelOpen = false;
                    controller->deleteLater();
                    updateButtons();
                });
                controller->start();
            }
            break;
        default:
            qDebug() << "未知章节号:" << chapterNumber;
            break;
    }
}

void ChallengeMode::loadProgress()
{
    unlockedLevelCount = ProgressManager::loadUnlockedLevel();
    if (unlockedLevelCount < 1) unlockedLevelCount = 1;
}

void ChallengeMode::saveProgress()
{
    ProgressManager::saveUnlockedLevel(unlockedLevelCount);
}

void ChallengeMode::resetProgress()
{
    unlockedLevelCount = 1;
    ProgressManager::reset();
    updateButtons();
}

void ChallengeMode::updateButtons()
{
    // 未解锁置灰不可点击；有窗口打开时全部禁用
    bool allDisabled = levelOpen;
    auto setBtn = [allDisabled, this](QPushButton* btn, int level){
        bool enabled = (!allDisabled) && (level <= unlockedLevelCount);
        btn->setEnabled(enabled);
        btn->setStyleSheet(btn->styleSheet() + QString("\nQPushButton:disabled { background-color: #cccccc; color: #888888; }"));
    };
    setBtn(ui->Choose01, 1);
    setBtn(ui->Choose02, 2);
    setBtn(ui->Choose03, 3);
    setBtn(ui->Choose04, 4);
    setBtn(ui->Choose05, 5);
}


