/********************************************************************************
** Form generated from reading UI file 'championshipmode.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHAMPIONSHIPMODE_H
#define UI_CHAMPIONSHIPMODE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_championshipMode
{
public:
    QWidget *centralwidget;
    QComboBox *chooseDifficulty;
    QPushButton *startButton;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *championshipMode)
    {
        if (championshipMode->objectName().isEmpty())
            championshipMode->setObjectName("championshipMode");
        championshipMode->resize(800, 600);
        centralwidget = new QWidget(championshipMode);
        centralwidget->setObjectName("centralwidget");
        chooseDifficulty = new QComboBox(centralwidget);
        chooseDifficulty->addItem(QString());
        chooseDifficulty->addItem(QString());
        chooseDifficulty->addItem(QString());
        chooseDifficulty->addItem(QString());
        chooseDifficulty->addItem(QString());
        chooseDifficulty->setObjectName("chooseDifficulty");
        chooseDifficulty->setGeometry(QRect(380, 260, 89, 27));
        startButton = new QPushButton(centralwidget);
        startButton->setObjectName("startButton");
        startButton->setGeometry(QRect(580, 430, 99, 28));
        championshipMode->setCentralWidget(centralwidget);
        menubar = new QMenuBar(championshipMode);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 24));
        championshipMode->setMenuBar(menubar);
        statusbar = new QStatusBar(championshipMode);
        statusbar->setObjectName("statusbar");
        championshipMode->setStatusBar(statusbar);

        retranslateUi(championshipMode);

        QMetaObject::connectSlotsByName(championshipMode);
    } // setupUi

    void retranslateUi(QMainWindow *championshipMode)
    {
        championshipMode->setWindowTitle(QCoreApplication::translate("championshipMode", "MainWindow", nullptr));
        chooseDifficulty->setItemText(0, QCoreApplication::translate("championshipMode", "3x3", nullptr));
        chooseDifficulty->setItemText(1, QCoreApplication::translate("championshipMode", "4x4", nullptr));
        chooseDifficulty->setItemText(2, QCoreApplication::translate("championshipMode", "5x5", nullptr));
        chooseDifficulty->setItemText(3, QCoreApplication::translate("championshipMode", "\344\270\211\350\247\222\345\275\242", nullptr));
        chooseDifficulty->setItemText(4, QCoreApplication::translate("championshipMode", "3x3\346\227\213\350\275\254", nullptr));

        chooseDifficulty->setCurrentText(QCoreApplication::translate("championshipMode", "3x3", nullptr));
        startButton->setText(QCoreApplication::translate("championshipMode", "\347\241\256\345\256\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class championshipMode: public Ui_championshipMode {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHAMPIONSHIPMODE_H
