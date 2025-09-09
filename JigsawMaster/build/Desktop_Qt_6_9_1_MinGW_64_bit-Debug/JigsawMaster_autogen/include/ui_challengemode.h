/********************************************************************************
** Form generated from reading UI file 'challengemode.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHALLENGEMODE_H
#define UI_CHALLENGEMODE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ChallengeMode
{
public:
    QWidget *centralwidget;
    QPushButton *Choose01;
    QPushButton *Choose02;
    QPushButton *Choose03;
    QPushButton *Choose04;
    QPushButton *Choose05;
    QPushButton *Choose06;
    QPushButton *Choose07;
    QPushButton *Choose08;
    QPushButton *Choose09;
    QPushButton *Choose10;
    QPushButton *Choose11;
    QPushButton *Choose12;
    QPushButton *Choose13;
    QPushButton *Choose14;
    QPushButton *Choose15;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *ChallengeMode)
    {
        if (ChallengeMode->objectName().isEmpty())
            ChallengeMode->setObjectName("ChallengeMode");
        ChallengeMode->resize(800, 600);
        centralwidget = new QWidget(ChallengeMode);
        centralwidget->setObjectName("centralwidget");
        Choose01 = new QPushButton(centralwidget);
        Choose01->setObjectName("Choose01");
        Choose01->setGeometry(QRect(140, 130, 50, 50));
        Choose02 = new QPushButton(centralwidget);
        Choose02->setObjectName("Choose02");
        Choose02->setGeometry(QRect(230, 130, 50, 50));
        Choose03 = new QPushButton(centralwidget);
        Choose03->setObjectName("Choose03");
        Choose03->setGeometry(QRect(320, 130, 50, 50));
        Choose04 = new QPushButton(centralwidget);
        Choose04->setObjectName("Choose04");
        Choose04->setGeometry(QRect(410, 130, 50, 50));
        Choose05 = new QPushButton(centralwidget);
        Choose05->setObjectName("Choose05");
        Choose05->setGeometry(QRect(500, 130, 50, 50));
        Choose06 = new QPushButton(centralwidget);
        Choose06->setObjectName("Choose06");
        Choose06->setGeometry(QRect(140, 210, 50, 50));
        Choose07 = new QPushButton(centralwidget);
        Choose07->setObjectName("Choose07");
        Choose07->setGeometry(QRect(230, 210, 50, 50));
        Choose08 = new QPushButton(centralwidget);
        Choose08->setObjectName("Choose08");
        Choose08->setGeometry(QRect(320, 210, 50, 50));
        Choose09 = new QPushButton(centralwidget);
        Choose09->setObjectName("Choose09");
        Choose09->setGeometry(QRect(410, 210, 50, 50));
        Choose10 = new QPushButton(centralwidget);
        Choose10->setObjectName("Choose10");
        Choose10->setGeometry(QRect(500, 210, 50, 50));
        Choose11 = new QPushButton(centralwidget);
        Choose11->setObjectName("Choose11");
        Choose11->setGeometry(QRect(140, 290, 50, 50));
        Choose12 = new QPushButton(centralwidget);
        Choose12->setObjectName("Choose12");
        Choose12->setGeometry(QRect(230, 290, 50, 50));
        Choose13 = new QPushButton(centralwidget);
        Choose13->setObjectName("Choose13");
        Choose13->setGeometry(QRect(320, 290, 50, 50));
        Choose14 = new QPushButton(centralwidget);
        Choose14->setObjectName("Choose14");
        Choose14->setGeometry(QRect(410, 290, 50, 50));
        Choose15 = new QPushButton(centralwidget);
        Choose15->setObjectName("Choose15");
        Choose15->setGeometry(QRect(500, 290, 50, 50));
        ChallengeMode->setCentralWidget(centralwidget);
        menubar = new QMenuBar(ChallengeMode);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 25));
        ChallengeMode->setMenuBar(menubar);
        statusbar = new QStatusBar(ChallengeMode);
        statusbar->setObjectName("statusbar");
        ChallengeMode->setStatusBar(statusbar);

        retranslateUi(ChallengeMode);

        QMetaObject::connectSlotsByName(ChallengeMode);
    } // setupUi

    void retranslateUi(QMainWindow *ChallengeMode)
    {
        ChallengeMode->setWindowTitle(QCoreApplication::translate("ChallengeMode", "MainWindow", nullptr));
        Choose01->setText(QCoreApplication::translate("ChallengeMode", "1", nullptr));
        Choose02->setText(QCoreApplication::translate("ChallengeMode", "2", nullptr));
        Choose03->setText(QCoreApplication::translate("ChallengeMode", "3", nullptr));
        Choose04->setText(QCoreApplication::translate("ChallengeMode", "4", nullptr));
        Choose05->setText(QCoreApplication::translate("ChallengeMode", "5", nullptr));
        Choose06->setText(QCoreApplication::translate("ChallengeMode", "6", nullptr));
        Choose07->setText(QCoreApplication::translate("ChallengeMode", "7", nullptr));
        Choose08->setText(QCoreApplication::translate("ChallengeMode", "8", nullptr));
        Choose09->setText(QCoreApplication::translate("ChallengeMode", "9", nullptr));
        Choose10->setText(QCoreApplication::translate("ChallengeMode", "10", nullptr));
        Choose11->setText(QCoreApplication::translate("ChallengeMode", "11", nullptr));
        Choose12->setText(QCoreApplication::translate("ChallengeMode", "12", nullptr));
        Choose13->setText(QCoreApplication::translate("ChallengeMode", "13", nullptr));
        Choose14->setText(QCoreApplication::translate("ChallengeMode", "14", nullptr));
        Choose15->setText(QCoreApplication::translate("ChallengeMode", "15", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ChallengeMode: public Ui_ChallengeMode {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHALLENGEMODE_H
