#ifndef STORYMODE_H
#define STORYMODE_H

#include <QMainWindow>
#include <QTimer>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include <QMouseEvent>
#include <QStringList>
#include <QDebug>

namespace Ui {
class StoryMode;
}

class StoryMode : public QMainWindow
{
    Q_OBJECT

public:
    explicit StoryMode(int chapterNumber, QWidget *parent = nullptr);
    ~StoryMode();

signals:
    void storyCompleted(int chapterNumber); // 剧情完成信号

private slots:
    void onMouseClicked();
    void onFadeInFinished();
    void onFadeOutFinished();

private:
    Ui::StoryMode *ui;
    
    // 剧情相关
    int currentChapter;
    int currentTextIndex;
    QStringList storyTexts;
    QStringList characterNames;
    QStringList backgroundImages;
    
    // 动画相关
    QPropertyAnimation *fadeInAnimation;
    QPropertyAnimation *fadeOutAnimation;
    QGraphicsOpacityEffect *opacityEffect;
    
    // 初始化函数
    void initializeStory();
    void setupAnimations();
    void loadChapterData();
    
    // 剧情控制函数
    void showNextText();
    void startFadeIn();
    void startFadeOut();
    void completeStory();
    
    // 重写鼠标事件
    void mousePressEvent(QMouseEvent *event) override;
    
    // 剧情数据 - 可以直接在这里修改剧情文本
    void setupChapter1Data();
    void setupChapter2Data();
    void setupChapter3Data();
    void setupChapter4Data();
    void setupChapter5Data();
};

#endif // STORYMODE_H
