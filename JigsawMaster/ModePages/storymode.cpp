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
        "旁白",
        "旁白",
        "旁白"
    };
    
    storyTexts = {
        "从前，在BIT内，有一群同学热爱着拼图。",
        "他们十分享受将一群碎拼图拼在一起的过程。",
        "一个明朗的下午，他们看着学校的景色，心生一计。",
        "他们根据学校的景色，制作了一幅拼图。"
    };
    
    backgroundImages = {
        ":/images/challenge/school.jpg"
    };
}

void StoryMode::setupChapter2Data()
{
    characterNames = {
        "旁白",
        "旁白",
        "旁白",
        "旁白",
        "BIT的恶龙"
    };
    
    storyTexts = {
        "完成学校的拼图之后，学校不知怎么回事突然变得一片暗淡",
        "他们抬头望去，看到了一条巨龙盘旋在天上",
        "似乎是吸收了C语言程序设计同学们的怨气，这条巨龙浑身散发着黑暗的气息",
        "后世在讲述这段历史时，称呼其为-BIT的恶龙",
        "BIT的同学们啊，我要吸收你们的所有快乐！"
    };
    
    backgroundImages = {
        ":/images/challenge/dragon.png"
    };
}

void StoryMode::setupChapter3Data()
{
    characterNames = {
        "旁白",
        "旁白",
        "旁白",
        "热爱拼图的同学们",
        "旁白"
    };
    
    storyTexts = {
        "BIT的巨龙盘悬着，向下吐出龙息。",
        "有一颗龙息掉落在北湖，砸中了羊驼。",
        "羊驼瞬间炸裂成了16块拼图碎片，这时热爱拼图的同学才明白，这是传说中拼图世界的巨龙。",
        "我们要保护BIT！",
        "热爱拼图的同学们团结了起来，下定了决心。"
    };
    
    backgroundImages = {
        ":/images/challenge/sheeptuo.jpg"
    };
}

void StoryMode::setupChapter4Data()
{
    characterNames = {
        "旁白",
        "旁白",
        "旁白",
        "旁白"
    };
    
    storyTexts = {
        "热爱拼图的BITer决心打败这条来自拼图世界的龙",
        "这条龙似乎已经吸收了许多学习C语言的同学们的快乐记忆",
        "同学们十分痛苦，而巨龙回到了老巢。",
        "热爱拼图的同学们紧随着，发现老巢的大门紧闭着，需要拼图才能打开。"
    };
    
    backgroundImages = {
        ":/images/challenge/door.jpg"
    };
}

void StoryMode::setupChapter5Data()
{
    characterNames = {
        "旁白",
        "BIT的恶龙",
        "旁白",
        "BIT的恶龙",
        "BIT的恶龙"
    };
    
    storyTexts = {
        "热爱拼图的同学进入了巨龙的老巢......",
        "哈哈哈哈哈哈哈哈哈哈哈哈",
        "恶龙发出了反派的笑声",
        "同学们的快乐记忆都被我吸收辣！",
        "想拿？那要看你有没有这个本事！"
    };
    
    backgroundImages = {
        ":/images/challenge/dragon.png"
    };
}
