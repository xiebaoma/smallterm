#include "challengemode.h"
#include "ui_challengemode.h"
#include "jigsaw33.h"
ChallengeMode::ChallengeMode(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ChallengeMode)
{
    //选关页面
    ui->setupUi(this);
    connect(ui->Choose01,&QPushButton::clicked,[=](){
        Jigsaw33* jigsaw33 =new Jigsaw33(":/images/images/fourthperson.jpg");
        jigsaw33->setAttribute(Qt::WA_DeleteOnClose);
        jigsaw33->show();
    });
    connect(ui->Choose02,&QPushButton::clicked,[=](){
        Jigsaw33* jigsaw33 =new Jigsaw33(":/images/C:/Users/chenxinyu/Desktop/puzzle-main/001_PuzzleGames/res/img/2.jpg");
        jigsaw33->setAttribute(Qt::WA_DeleteOnClose);
        jigsaw33->show();
    });
    connect(ui->Choose03,&QPushButton::clicked,[=](){
        Jigsaw33* jigsaw33 =new Jigsaw33(":/images/C:/Users/chenxinyu/Desktop/puzzle-main/001_PuzzleGames/res/img/3.jpg");
        jigsaw33->setAttribute(Qt::WA_DeleteOnClose);
        jigsaw33->show();
    });
}

ChallengeMode::~ChallengeMode()
{
    delete ui;
}


