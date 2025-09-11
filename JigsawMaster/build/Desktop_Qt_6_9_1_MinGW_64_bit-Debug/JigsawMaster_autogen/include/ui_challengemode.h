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
        Choose01->setGeometry(QRect(200, 230, 50, 50));
        Choose02 = new QPushButton(centralwidget);
        Choose02->setObjectName("Choose02");
        Choose02->setGeometry(QRect(290, 230, 50, 50));
        Choose03 = new QPushButton(centralwidget);
        Choose03->setObjectName("Choose03");
        Choose03->setGeometry(QRect(380, 230, 50, 50));
        Choose04 = new QPushButton(centralwidget);
        Choose04->setObjectName("Choose04");
        Choose04->setGeometry(QRect(470, 230, 50, 50));
        Choose05 = new QPushButton(centralwidget);
        Choose05->setObjectName("Choose05");
        Choose05->setGeometry(QRect(560, 230, 50, 50));
        ChallengeMode->setCentralWidget(centralwidget);
        menubar = new QMenuBar(ChallengeMode);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 24));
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
    } // retranslateUi

};

namespace Ui {
    class ChallengeMode: public Ui_ChallengeMode {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHALLENGEMODE_H
