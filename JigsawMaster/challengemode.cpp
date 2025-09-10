#include "challengemode.h"
#include "ui_challengemode.h"
#include "./JigsawPages/jigsaw33.h"
#include <QStackedWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPropertyAnimation>
#include <QDebug>

ChallengeMode::ChallengeMode(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ChallengeMode)
{

    ui->setupUi(this);

    QStackedWidget* stackedWidget = new QStackedWidget(this);
    setCentralWidget(stackedWidget);

    QWidget* selectionPage = new QWidget();
    QVBoxLayout* selectionLayout = new QVBoxLayout(selectionPage);

    QWidget* buttonContainer = new QWidget();
    QHBoxLayout* buttonLayout = new QHBoxLayout(buttonContainer);

    ui->Choose01->setMaximumWidth(200);
    ui->Choose02->setMaximumWidth(200);
    ui->Choose03->setMaximumWidth(200);


   //设置按钮的点击和悬停效果
    QString buttonStyle = R"(
        QPushButton {
            padding: 20px;
            border: 1px solid #555;
            border-radius: 5px;
            background-color: #e0e0e0;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #d0d0d0;
            border: 2px solid #333;
        }
        QPushButton:pressed {
            background-color: #b0b0b0;
            border: 2px solid #111;
            padding: 22px; /* 模拟按下时稍小的效果 */
        }
    )";
    ui->Choose01->setStyleSheet(buttonStyle);
    ui->Choose02->setStyleSheet(buttonStyle);
    ui->Choose03->setStyleSheet(buttonStyle);

    buttonLayout->addWidget(ui->Choose01);
    buttonLayout->addWidget(ui->Choose02);
    buttonLayout->addWidget(ui->Choose03);

    // 设置按钮的间距
    buttonLayout->setSpacing(20);

    selectionLayout->addStretch();
    selectionLayout->addWidget(buttonContainer, 0, Qt::AlignHCenter);
    selectionLayout->addStretch();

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

    stackedWidget->setCurrentWidget(selectionPage);
}

ChallengeMode::~ChallengeMode()
{
    delete ui;
}
