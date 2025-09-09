#include "challengemode.h"
#include "ui_challengemode.h"
#include "./JigsawPages/jigsaw33.h"
ChallengeMode::ChallengeMode(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ChallengeMode)
{
    //选关页面
    ui->setupUi(this);
    connect(ui->Choose01,&QPushButton::clicked,[=](){
        Jigsaw33* jigsaw33 =new Jigsaw33("://images/images/star.jpg");
        jigsaw33->setAttribute(Qt::WA_DeleteOnClose);
        jigsaw33->show();
    });
    connect(ui->Choose02,&QPushButton::clicked,[=](){
        Jigsaw33* jigsaw33 =new Jigsaw33("://images/images/wallpiece.jpg");
        jigsaw33->setAttribute(Qt::WA_DeleteOnClose);
        jigsaw33->show();
    });
    connect(ui->Choose03,&QPushButton::clicked,[=](){
        Jigsaw33* jigsaw33 =new Jigsaw33("://images/images/youth.jpg");
        jigsaw33->setAttribute(Qt::WA_DeleteOnClose);
        jigsaw33->show();
    });
}

ChallengeMode::~ChallengeMode()
{
    delete ui;
}


