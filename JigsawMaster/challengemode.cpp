
#include "challengemode.h"
#include "ui_challengemode.h"
#include "./JigsawPages/jigsaw33.h"
#include "./ModePages/storymode.h"
ChallengeMode::ChallengeMode(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ChallengeMode)
{
    //选关页面
    ui->setupUi(this);
    connect(ui->Choose01,&QPushButton::clicked,[=](){
        StoryMode* story = new StoryMode(1, this);
        connect(story, &StoryMode::storyCompleted, this, [=](int chapterNumber){
            onChapterCompleted(chapterNumber);
        });
        story->show();
    });
    connect(ui->Choose02,&QPushButton::clicked,[=](){
        StoryMode* story = new StoryMode(2, this);
        connect(story, &StoryMode::storyCompleted, this, [=](int chapterNumber){
            onChapterCompleted(chapterNumber);
        });
        story->show();
    });
    connect(ui->Choose03,&QPushButton::clicked,[=](){
        StoryMode* story = new StoryMode(3, this);
        connect(story, &StoryMode::storyCompleted, this, [=](int chapterNumber){
            onChapterCompleted(chapterNumber);
        });
        story->show();
    });
    connect(ui->Choose04,&QPushButton::clicked,[=](){
        StoryMode* story = new StoryMode(4, this);
        connect(story, &StoryMode::storyCompleted, this, [=](int chapterNumber){
            onChapterCompleted(chapterNumber);
        });
        story->show();
    });
    connect(ui->Choose05,&QPushButton::clicked,[=](){
        StoryMode* story = new StoryMode(5, this);
        connect(story, &StoryMode::storyCompleted, this, [=](int chapterNumber){
            onChapterCompleted(chapterNumber);
        });
        story->show();
    });
}

ChallengeMode::~ChallengeMode()
{
    delete ui;
}

void ChallengeMode::onChapterCompleted(int chapterNumber)
{
    qDebug() << "章节完成，章节号:" << chapterNumber;
    
    // 根据章节号跳转到对应的拼图
    switch (chapterNumber) {
        case 1:
            {
                Jigsaw33* jigsaw33 = new Jigsaw33("://images/images/star.jpg");
                jigsaw33->setAttribute(Qt::WA_DeleteOnClose);
                jigsaw33->show();
            }
            break;
        case 2:
            {
                Jigsaw33* jigsaw33 = new Jigsaw33("://images/images/wallpiece.jpg");
                jigsaw33->setAttribute(Qt::WA_DeleteOnClose);
                jigsaw33->show();
            }
            break;
        case 3:
            {
                Jigsaw33* jigsaw33 = new Jigsaw33("://images/images/youth.jpg");
                jigsaw33->setAttribute(Qt::WA_DeleteOnClose);
                jigsaw33->show();
            }
            break;
        case 4:
            {
                Jigsaw33* jigsaw33 = new Jigsaw33("://images/images/star.jpg");
                jigsaw33->setAttribute(Qt::WA_DeleteOnClose);
                jigsaw33->show();
            }
            break;
        case 5:
            {
                Jigsaw33* jigsaw33 = new Jigsaw33("://images/images/wallpiece.jpg");
                jigsaw33->setAttribute(Qt::WA_DeleteOnClose);
                jigsaw33->show();
            }
            break;
        default:
            qDebug() << "未知章节号:" << chapterNumber;
            break;
    }
}


