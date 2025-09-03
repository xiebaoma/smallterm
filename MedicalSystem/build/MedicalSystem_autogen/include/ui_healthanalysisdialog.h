/********************************************************************************
** Form generated from reading UI file 'healthanalysisdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_HEALTHANALYSISDIALOG_H
#define UI_HEALTHANALYSISDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_HealthAnalysisDialog
{
public:
    QVBoxLayout *verticalLayout;
    QStackedWidget *stackedWidget;
    QWidget *questionPage;
    QVBoxLayout *verticalLayout_2;
    QLabel *titleLabel;
    QGroupBox *questionGroupBox;
    QVBoxLayout *verticalLayout_3;
    QLabel *questionLabel;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QVBoxLayout *verticalLayout_4;
    QVBoxLayout *optionsLayout;
    QSpacerItem *verticalSpacer;
    QWidget *navigationWidget;
    QHBoxLayout *horizontalLayout;
    QPushButton *prevButton;
    QSpacerItem *horizontalSpacer;
    QPushButton *nextButton;
    QPushButton *submitButton;
    QWidget *resultPage;
    QVBoxLayout *verticalLayout_5;
    QLabel *resultTitleLabel;
    QLabel *scoreLabel;
    QTextEdit *adviceTextEdit;
    QPushButton *closeButton;

    void setupUi(QDialog *HealthAnalysisDialog)
    {
        if (HealthAnalysisDialog->objectName().isEmpty())
            HealthAnalysisDialog->setObjectName("HealthAnalysisDialog");
        HealthAnalysisDialog->resize(600, 500);
        HealthAnalysisDialog->setMinimumSize(QSize(500, 400));
        verticalLayout = new QVBoxLayout(HealthAnalysisDialog);
        verticalLayout->setObjectName("verticalLayout");
        stackedWidget = new QStackedWidget(HealthAnalysisDialog);
        stackedWidget->setObjectName("stackedWidget");
        questionPage = new QWidget();
        questionPage->setObjectName("questionPage");
        verticalLayout_2 = new QVBoxLayout(questionPage);
        verticalLayout_2->setObjectName("verticalLayout_2");
        titleLabel = new QLabel(questionPage);
        titleLabel->setObjectName("titleLabel");
        QFont font;
        font.setPointSize(14);
        font.setBold(true);
        titleLabel->setFont(font);
        titleLabel->setAlignment(Qt::AlignCenter);
        titleLabel->setStyleSheet(QString::fromUtf8("QLabel { color: #2c3e50; padding: 10px; }"));

        verticalLayout_2->addWidget(titleLabel);

        questionGroupBox = new QGroupBox(questionPage);
        questionGroupBox->setObjectName("questionGroupBox");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(questionGroupBox->sizePolicy().hasHeightForWidth());
        questionGroupBox->setSizePolicy(sizePolicy);
        verticalLayout_3 = new QVBoxLayout(questionGroupBox);
        verticalLayout_3->setObjectName("verticalLayout_3");
        questionLabel = new QLabel(questionGroupBox);
        questionLabel->setObjectName("questionLabel");
        QFont font1;
        font1.setPointSize(12);
        font1.setBold(false);
        questionLabel->setFont(font1);
        questionLabel->setWordWrap(true);
        questionLabel->setStyleSheet(QString::fromUtf8("QLabel { padding: 5px; }"));

        verticalLayout_3->addWidget(questionLabel);

        scrollArea = new QScrollArea(questionGroupBox);
        scrollArea->setObjectName("scrollArea");
        scrollArea->setWidgetResizable(true);
        scrollArea->setStyleSheet(QString::fromUtf8("QScrollArea { border: none; }"));
        scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName("scrollAreaWidgetContents");
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 558, 200));
        verticalLayout_4 = new QVBoxLayout(scrollAreaWidgetContents);
        verticalLayout_4->setObjectName("verticalLayout_4");
        optionsLayout = new QVBoxLayout();
        optionsLayout->setSpacing(8);
        optionsLayout->setObjectName("optionsLayout");
        optionsLayout->setContentsMargins(10, 10, 10, 10);

        verticalLayout_4->addLayout(optionsLayout);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_4->addItem(verticalSpacer);

        scrollArea->setWidget(scrollAreaWidgetContents);

        verticalLayout_3->addWidget(scrollArea);


        verticalLayout_2->addWidget(questionGroupBox);

        navigationWidget = new QWidget(questionPage);
        navigationWidget->setObjectName("navigationWidget");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(navigationWidget->sizePolicy().hasHeightForWidth());
        navigationWidget->setSizePolicy(sizePolicy1);
        horizontalLayout = new QHBoxLayout(navigationWidget);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        prevButton = new QPushButton(navigationWidget);
        prevButton->setObjectName("prevButton");
        prevButton->setMinimumSize(QSize(80, 30));
        prevButton->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #95a5a6; color: white; border: none; padding: 8px 16px; border-radius: 4px; }\n"
"              QPushButton:hover { background-color: #7f8c8d; }\n"
"              QPushButton:disabled { background-color: #bdc3c7; }"));

        horizontalLayout->addWidget(prevButton);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        nextButton = new QPushButton(navigationWidget);
        nextButton->setObjectName("nextButton");
        nextButton->setMinimumSize(QSize(80, 30));
        nextButton->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #3498db; color: white; border: none; padding: 8px 16px; border-radius: 4px; }\n"
"              QPushButton:hover { background-color: #2980b9; }\n"
"              QPushButton:disabled { background-color: #bdc3c7; }"));

        horizontalLayout->addWidget(nextButton);

        submitButton = new QPushButton(navigationWidget);
        submitButton->setObjectName("submitButton");
        submitButton->setMinimumSize(QSize(80, 30));
        submitButton->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #27ae60; color: white; border: none; padding: 8px 16px; border-radius: 4px; }\n"
"              QPushButton:hover { background-color: #229954; }\n"
"              QPushButton:disabled { background-color: #bdc3c7; }"));

        horizontalLayout->addWidget(submitButton);


        verticalLayout_2->addWidget(navigationWidget);

        stackedWidget->addWidget(questionPage);
        resultPage = new QWidget();
        resultPage->setObjectName("resultPage");
        verticalLayout_5 = new QVBoxLayout(resultPage);
        verticalLayout_5->setObjectName("verticalLayout_5");
        resultTitleLabel = new QLabel(resultPage);
        resultTitleLabel->setObjectName("resultTitleLabel");
        resultTitleLabel->setFont(font);
        resultTitleLabel->setAlignment(Qt::AlignCenter);
        resultTitleLabel->setStyleSheet(QString::fromUtf8("QLabel { color: #2c3e50; padding: 10px; }"));

        verticalLayout_5->addWidget(resultTitleLabel);

        scoreLabel = new QLabel(resultPage);
        scoreLabel->setObjectName("scoreLabel");
        QFont font2;
        font2.setPointSize(16);
        font2.setBold(true);
        scoreLabel->setFont(font2);
        scoreLabel->setAlignment(Qt::AlignCenter);
        scoreLabel->setStyleSheet(QString::fromUtf8("QLabel { color: #e74c3c; padding: 10px; }"));

        verticalLayout_5->addWidget(scoreLabel);

        adviceTextEdit = new QTextEdit(resultPage);
        adviceTextEdit->setObjectName("adviceTextEdit");
        adviceTextEdit->setFont(font1);
        adviceTextEdit->setReadOnly(true);
        adviceTextEdit->setStyleSheet(QString::fromUtf8("QTextEdit { background-color: #f8f9fa; border: 1px solid #dee2e6; border-radius: 4px; padding: 10px; }"));

        verticalLayout_5->addWidget(adviceTextEdit);

        closeButton = new QPushButton(resultPage);
        closeButton->setObjectName("closeButton");
        closeButton->setMinimumSize(QSize(100, 35));
        closeButton->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #2c3e50; color: white; border: none; padding: 10px 20px; border-radius: 4px; }\n"
"           QPushButton:hover { background-color: #1a252f; }"));

        verticalLayout_5->addWidget(closeButton);

        stackedWidget->addWidget(resultPage);

        verticalLayout->addWidget(stackedWidget);


        retranslateUi(HealthAnalysisDialog);

        stackedWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(HealthAnalysisDialog);
    } // setupUi

    void retranslateUi(QDialog *HealthAnalysisDialog)
    {
        HealthAnalysisDialog->setWindowTitle(QCoreApplication::translate("HealthAnalysisDialog", "\345\201\245\345\272\267\345\210\206\346\236\220\347\263\273\347\273\237", nullptr));
        titleLabel->setText(QCoreApplication::translate("HealthAnalysisDialog", "\345\201\245\345\272\267\347\212\266\345\206\265\350\260\203\346\237\245\351\227\256\345\215\267", nullptr));
        questionGroupBox->setTitle(QCoreApplication::translate("HealthAnalysisDialog", "\351\227\256\351\242\230", nullptr));
        questionLabel->setText(QCoreApplication::translate("HealthAnalysisDialog", "\350\257\267\351\200\211\346\213\251\346\202\250\347\232\204\347\255\224\346\241\210\357\274\232", nullptr));
        prevButton->setText(QCoreApplication::translate("HealthAnalysisDialog", "\344\270\212\344\270\200\351\242\230", nullptr));
        nextButton->setText(QCoreApplication::translate("HealthAnalysisDialog", "\344\270\213\344\270\200\351\242\230", nullptr));
        submitButton->setText(QCoreApplication::translate("HealthAnalysisDialog", "\346\217\220\344\272\244\347\255\224\345\215\267", nullptr));
        resultTitleLabel->setText(QCoreApplication::translate("HealthAnalysisDialog", "\345\201\245\345\272\267\345\210\206\346\236\220\347\273\223\346\236\234", nullptr));
        scoreLabel->setText(QCoreApplication::translate("HealthAnalysisDialog", "\346\202\250\347\232\204\345\201\245\345\272\267\350\257\204\345\210\206\357\274\232 --/\345\210\206", nullptr));
        adviceTextEdit->setPlaceholderText(QCoreApplication::translate("HealthAnalysisDialog", "\346\255\243\345\234\250\350\216\267\345\217\226\345\201\245\345\272\267\345\273\272\350\256\256...", nullptr));
        closeButton->setText(QCoreApplication::translate("HealthAnalysisDialog", "\345\205\263\351\227\255", nullptr));
    } // retranslateUi

};

namespace Ui {
    class HealthAnalysisDialog: public Ui_HealthAnalysisDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HEALTHANALYSISDIALOG_H
