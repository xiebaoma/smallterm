/********************************************************************************
** Form generated from reading UI file 'jigsaw33rotate.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_JIGSAW33ROTATE_H
#define UI_JIGSAW33ROTATE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Jigsaw33Rotate
{
public:
    QWidget *centralwidget;
    QLabel *Location1;
    QLabel *Location2;
    QLabel *Location3;
    QLabel *Location6;
    QLabel *Location4;
    QLabel *Location5;
    QLabel *Location9;
    QLabel *Location7;
    QLabel *Location8;
    QPushButton *uploadButton;
    QLabel *originalLabel;
    QLabel *timertxt;
    QLabel *instructionLabel;
    QStatusBar *statusbar;
    QMenuBar *menubar;

    void setupUi(QMainWindow *Jigsaw33Rotate)
    {
        if (Jigsaw33Rotate->objectName().isEmpty())
            Jigsaw33Rotate->setObjectName("Jigsaw33Rotate");
        Jigsaw33Rotate->resize(800, 600);
        centralwidget = new QWidget(Jigsaw33Rotate);
        centralwidget->setObjectName("centralwidget");
        Location1 = new QLabel(centralwidget);
        Location1->setObjectName("Location1");
        Location1->setGeometry(QRect(320, 130, 100, 100));
        Location1->setFrameShape(QFrame::Shape::Box);
        Location2 = new QLabel(centralwidget);
        Location2->setObjectName("Location2");
        Location2->setGeometry(QRect(420, 130, 100, 100));
        Location2->setFrameShape(QFrame::Shape::Box);
        Location3 = new QLabel(centralwidget);
        Location3->setObjectName("Location3");
        Location3->setGeometry(QRect(520, 130, 100, 100));
        Location3->setFrameShape(QFrame::Shape::Box);
        Location6 = new QLabel(centralwidget);
        Location6->setObjectName("Location6");
        Location6->setGeometry(QRect(520, 230, 100, 100));
        Location6->setFrameShape(QFrame::Shape::Box);
        Location4 = new QLabel(centralwidget);
        Location4->setObjectName("Location4");
        Location4->setGeometry(QRect(320, 230, 100, 100));
        Location4->setFrameShape(QFrame::Shape::Box);
        Location5 = new QLabel(centralwidget);
        Location5->setObjectName("Location5");
        Location5->setGeometry(QRect(420, 230, 100, 100));
        Location5->setFrameShape(QFrame::Shape::Box);
        Location9 = new QLabel(centralwidget);
        Location9->setObjectName("Location9");
        Location9->setGeometry(QRect(520, 330, 100, 100));
        Location9->setFrameShape(QFrame::Shape::Box);
        Location7 = new QLabel(centralwidget);
        Location7->setObjectName("Location7");
        Location7->setGeometry(QRect(320, 330, 100, 100));
        Location7->setFrameShape(QFrame::Shape::Box);
        Location8 = new QLabel(centralwidget);
        Location8->setObjectName("Location8");
        Location8->setGeometry(QRect(420, 330, 100, 100));
        Location8->setFrameShape(QFrame::Shape::Box);
        uploadButton = new QPushButton(centralwidget);
        uploadButton->setObjectName("uploadButton");
        uploadButton->setGeometry(QRect(590, 470, 141, 51));
        QFont font;
        font.setPointSize(15);
        uploadButton->setFont(font);
        originalLabel = new QLabel(centralwidget);
        originalLabel->setObjectName("originalLabel");
        originalLabel->setGeometry(QRect(120, 380, 121, 161));
        originalLabel->setFrameShape(QFrame::Shape::Box);
        timertxt = new QLabel(centralwidget);
        timertxt->setObjectName("timertxt");
        timertxt->setGeometry(QRect(520, 40, 221, 41));
        QFont font1;
        font1.setPointSize(20);
        timertxt->setFont(font1);
        instructionLabel = new QLabel(centralwidget);
        instructionLabel->setObjectName("instructionLabel");
        instructionLabel->setGeometry(QRect(50, 40, 300, 60));
        QFont font2;
        font2.setPointSize(12);
        instructionLabel->setFont(font2);
        instructionLabel->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);
        instructionLabel->setWordWrap(true);
        Jigsaw33Rotate->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(Jigsaw33Rotate);
        statusbar->setObjectName("statusbar");
        Jigsaw33Rotate->setStatusBar(statusbar);
        menubar = new QMenuBar(Jigsaw33Rotate);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 24));
        Jigsaw33Rotate->setMenuBar(menubar);

        retranslateUi(Jigsaw33Rotate);

        QMetaObject::connectSlotsByName(Jigsaw33Rotate);
    } // setupUi

    void retranslateUi(QMainWindow *Jigsaw33Rotate)
    {
        Jigsaw33Rotate->setWindowTitle(QCoreApplication::translate("Jigsaw33Rotate", "\345\217\257\346\227\213\350\275\254\346\213\274\345\233\276\346\270\270\346\210\217", nullptr));
        Location1->setText(QString());
        Location2->setText(QString());
        Location3->setText(QString());
        Location6->setText(QString());
        Location4->setText(QString());
        Location5->setText(QString());
        Location9->setText(QString());
        Location7->setText(QString());
        Location8->setText(QString());
        uploadButton->setText(QCoreApplication::translate("Jigsaw33Rotate", "\345\274\200\345\247\213\346\270\270\346\210\217", nullptr));
        originalLabel->setText(QString());
        timertxt->setText(QCoreApplication::translate("Jigsaw33Rotate", "TextLabel", nullptr));
        instructionLabel->setText(QCoreApplication::translate("Jigsaw33Rotate", "\346\213\226\346\213\275\346\213\274\345\233\276\345\235\227\345\210\260\346\255\243\347\241\256\344\275\215\347\275\256\n"
"\346\214\211\344\275\217\346\213\274\345\233\276\345\235\227\346\227\266\346\214\211\347\251\272\346\240\274\351\224\256\345\217\257\346\227\213\350\275\254", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Jigsaw33Rotate: public Ui_Jigsaw33Rotate {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_JIGSAW33ROTATE_H
