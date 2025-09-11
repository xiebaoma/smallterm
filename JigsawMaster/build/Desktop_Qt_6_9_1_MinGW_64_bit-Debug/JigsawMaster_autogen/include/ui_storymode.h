/********************************************************************************
** Form generated from reading UI file 'storymode.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_STORYMODE_H
#define UI_STORYMODE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_StoryMode
{
public:
    QWidget *centralwidget;
    QLabel *backgroundLabel;
    QWidget *dialogWidget;
    QLabel *characterNameLabel;
    QLabel *dialogTextLabel;
    QLabel *clickHintLabel;
    QLabel *chapterTitleLabel;

    void setupUi(QMainWindow *StoryMode)
    {
        if (StoryMode->objectName().isEmpty())
            StoryMode->setObjectName("StoryMode");
        StoryMode->resize(1000, 700);
        centralwidget = new QWidget(StoryMode);
        centralwidget->setObjectName("centralwidget");
        backgroundLabel = new QLabel(centralwidget);
        backgroundLabel->setObjectName("backgroundLabel");
        backgroundLabel->setGeometry(QRect(0, 0, 1000, 700));
        backgroundLabel->setStyleSheet(QString::fromUtf8("QLabel { \n"
"       background-color: #2c3e50; \n"
"       border: none; \n"
"     }"));
        backgroundLabel->setScaledContents(true);
        dialogWidget = new QWidget(centralwidget);
        dialogWidget->setObjectName("dialogWidget");
        dialogWidget->setGeometry(QRect(50, 450, 900, 200));
        dialogWidget->setStyleSheet(QString::fromUtf8("QWidget { \n"
"       background-color: rgba(0, 0, 0, 180); \n"
"       border: 1px solid #666;\n"
"     }"));
        characterNameLabel = new QLabel(dialogWidget);
        characterNameLabel->setObjectName("characterNameLabel");
        characterNameLabel->setGeometry(QRect(20, 10, 200, 30));
        characterNameLabel->setStyleSheet(QString::fromUtf8("QLabel { \n"
"        color: #f39c12; \n"
"        font-size: 16px; \n"
"        font-weight: bold; \n"
"        background-color: transparent;\n"
"        border: none;\n"
"      }"));
        dialogTextLabel = new QLabel(dialogWidget);
        dialogTextLabel->setObjectName("dialogTextLabel");
        dialogTextLabel->setGeometry(QRect(20, 50, 860, 100));
        dialogTextLabel->setStyleSheet(QString::fromUtf8("QLabel { \n"
"        color: white; \n"
"        font-size: 14px; \n"
"        background-color: transparent;\n"
"        border: none;\n"
"      }"));
        dialogTextLabel->setWordWrap(true);
        dialogTextLabel->setAlignment(Qt::AlignTop);
        clickHintLabel = new QLabel(dialogWidget);
        clickHintLabel->setObjectName("clickHintLabel");
        clickHintLabel->setGeometry(QRect(20, 160, 860, 30));
        clickHintLabel->setStyleSheet(QString::fromUtf8("QLabel { \n"
"        color: #999; \n"
"        font-size: 11px; \n"
"        background-color: transparent;\n"
"        border: none;\n"
"      }"));
        clickHintLabel->setAlignment(Qt::AlignRight);
        chapterTitleLabel = new QLabel(centralwidget);
        chapterTitleLabel->setObjectName("chapterTitleLabel");
        chapterTitleLabel->setGeometry(QRect(50, 50, 900, 60));
        chapterTitleLabel->setStyleSheet(QString::fromUtf8("QLabel { \n"
"       color: #e74c3c; \n"
"       font-size: 24px; \n"
"       font-weight: bold; \n"
"       background-color: rgba(0, 0, 0, 120);\n"
"       border: 1px solid #666;\n"
"     }"));
        chapterTitleLabel->setAlignment(Qt::AlignCenter);
        StoryMode->setCentralWidget(centralwidget);

        retranslateUi(StoryMode);

        QMetaObject::connectSlotsByName(StoryMode);
    } // setupUi

    void retranslateUi(QMainWindow *StoryMode)
    {
        StoryMode->setWindowTitle(QCoreApplication::translate("StoryMode", "\345\211\247\346\203\205\346\250\241\345\274\217", nullptr));
        backgroundLabel->setText(QString());
        characterNameLabel->setText(QCoreApplication::translate("StoryMode", "\350\247\222\350\211\262\345\220\215\347\247\260", nullptr));
        dialogTextLabel->setText(QCoreApplication::translate("StoryMode", "\350\277\231\351\207\214\346\230\257\345\211\247\346\203\205\346\226\207\346\234\254\345\206\205\345\256\271\357\274\214\347\202\271\345\207\273\351\274\240\346\240\207\347\273\247\347\273\255\344\270\213\344\270\200\345\217\245...", nullptr));
        clickHintLabel->setText(QCoreApplication::translate("StoryMode", "\347\202\271\345\207\273\351\274\240\346\240\207\347\273\247\347\273\255...", nullptr));
        chapterTitleLabel->setText(QCoreApplication::translate("StoryMode", "\347\254\2541\345\205\263\357\274\232\345\274\200\345\247\213\347\232\204\346\225\205\344\272\213", nullptr));
    } // retranslateUi

};

namespace Ui {
    class StoryMode: public Ui_StoryMode {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_STORYMODE_H
