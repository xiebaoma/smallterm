#include "storymode.h"
#include "ui_storymode.h"
#include <QDebug>
#include <QMouseEvent>

StoryMode::StoryMode(int chapterNumber, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::StoryMode)
    , currentChapter(chapterNumber)
    , currentTextIndex(0)
    , fadeInAnimation(nullptr)
    , fadeOutAnimation(nullptr)
    , opacityEffect(nullptr)
{
    ui->setupUi(this);
    
    // 设置窗口属性
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_DeleteOnClose);
    
    // 初始化
    initializeStory();
    setupAnimations();
    loadChapterData();
    
    // 显示第一句剧情
    showNextText();
}

StoryMode::~StoryMode()
{
    delete ui;
}

void StoryMode::initializeStory()
{
    currentTextIndex = 0;
    storyTexts.clear();
    characterNames.clear();
    backgroundImages.clear();
}

void StoryMode::setupAnimations()
{
    // 设置透明度效果
    opacityEffect = new QGraphicsOpacityEffect(this);
    ui->dialogTextLabel->setGraphicsEffect(opacityEffect);
    
    // 设置淡入动画 - 简化动画时间
    fadeInAnimation = new QPropertyAnimation(opacityEffect, "opacity", this);
    fadeInAnimation->setDuration(300);
    fadeInAnimation->setStartValue(0.0);
    fadeInAnimation->setEndValue(1.0);
    fadeInAnimation->setEasingCurve(QEasingCurve::OutQuad);
    
    // 设置淡出动画 - 简化动画时间
    fadeOutAnimation = new QPropertyAnimation(opacityEffect, "opacity", this);
    fadeOutAnimation->setDuration(200);
    fadeOutAnimation->setStartValue(1.0);
    fadeOutAnimation->setEndValue(0.0);
    fadeOutAnimation->setEasingCurve(QEasingCurve::InQuad);
    
    // 连接动画信号
    connect(fadeInAnimation, &QPropertyAnimation::finished, this, &StoryMode::onFadeInFinished);
    connect(fadeOutAnimation, &QPropertyAnimation::finished, this, &StoryMode::onFadeOutFinished);
}

void StoryMode::loadChapterData()
{
    switch (currentChapter) {
        case 1:
            setupChapter1Data();
            break;
        case 2:
            setupChapter2Data();
            break;
        case 3:
            setupChapter3Data();
            break;
        case 4:
            setupChapter4Data();
            break;
        case 5:
            setupChapter5Data();
            break;
        default:
            qDebug() << "未知章节:" << currentChapter;
            break;
    }
    
    // 设置章节标题
    ui->chapterTitleLabel->setText(QString("第%1关：%2").arg(currentChapter).arg(characterNames.isEmpty() ? "未知章节" : characterNames.first()));
    
    // 设置背景图片 - 简化背景设置
    if (!backgroundImages.isEmpty()) {
        QPixmap bgPixmap(backgroundImages.first());
        if (!bgPixmap.isNull()) {
            ui->backgroundLabel->setPixmap(bgPixmap.scaled(ui->backgroundLabel->size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
        }
    }
}

void StoryMode::showNextText()
{
    if (currentTextIndex >= storyTexts.size()) {
        completeStory();
        return;
    }
    
    // 设置角色名称和对话文本
    if (currentTextIndex < characterNames.size()) {
        ui->characterNameLabel->setText(characterNames[currentTextIndex]);
    }
    
    if (currentTextIndex < storyTexts.size()) {
        ui->dialogTextLabel->setText(storyTexts[currentTextIndex]);
    }
    
    // 直接显示文本，不使用动画以提高性能
    opacityEffect->setOpacity(1.0);
    ui->clickHintLabel->setText("点击鼠标继续...");
}

void StoryMode::startFadeIn()
{
    opacityEffect->setOpacity(0.0);
    fadeInAnimation->start();
}

void StoryMode::startFadeOut()
{
    fadeOutAnimation->start();
}

void StoryMode::onFadeInFinished()
{
    // 淡入完成，等待用户点击
    ui->clickHintLabel->setText("点击鼠标继续...");
}

void StoryMode::onFadeOutFinished()
{
    // 淡出完成，显示下一句
    currentTextIndex++;
    showNextText();
}

void StoryMode::completeStory()
{
    qDebug() << "剧情完成，章节:" << currentChapter;
    emit storyCompleted(currentChapter);
    close();
}

void StoryMode::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        onMouseClicked();
    }
    QMainWindow::mousePressEvent(event);
}

void StoryMode::onMouseClicked()
{
    // 直接切换到下一句，不使用动画
    currentTextIndex++;
    showNextText();
}

// ========== 剧情数据设置函数 ==========
// 在这里可以直接修改剧情文本

void StoryMode::setupChapter1Data()
{
    characterNames = {
        "旁白",
        "主角"
    };
    
    storyTexts = {
        "在一个遥远的拼图王国里，住着一位年轻的拼图师...",
        "今天，我要开始我的第一次冒险！"
    };
    
    backgroundImages = {
        "://images/images/boat.jpg"
    };
}

void StoryMode::setupChapter2Data()
{
    characterNames = {
        "旁白",
        "导师"
    };
    
    storyTexts = {
        "经过第一关的考验，主角来到了更复杂的拼图世界...",
        "很好，你已经掌握了基础技巧。现在，让我们挑战更难的拼图！"
    };
    
    backgroundImages = {
        "://images/images/cable.jpg"
    };
}

void StoryMode::setupChapter3Data()
{
    characterNames = {
        "旁白",
        "智者"
    };
    
    storyTexts = {
        "第三关的挑战更加艰巨，拼图的数量和复杂度都大大增加...",
        "仔细观察每个拼图块的边缘和颜色，它们都有独特的特征..."
    };
    
    backgroundImages = {
        "://images/images/coastal.jpg"
    };
}

void StoryMode::setupChapter4Data()
{
    characterNames = {
        "旁白",
        "守护者"
    };
    
    storyTexts = {
        "第四关的考验来到了拼图王国的核心区域...",
        "只有真正的拼图大师才能理解这些古老拼图的秘密..."
    };
    
    backgroundImages = {
        "://images/images/cobblestone.jpg"
    };
}

void StoryMode::setupChapter5Data()
{
    characterNames = {
        "旁白",
        "拼图之王"
    };
    
    storyTexts = {
        "最后一关，主角来到了拼图王国的最高殿堂...",
        "只有通过所有考验的拼图师才能获得我的认可..."
    };
    
    backgroundImages = {
        "://images/images/eagle.jpg"
    };
}
