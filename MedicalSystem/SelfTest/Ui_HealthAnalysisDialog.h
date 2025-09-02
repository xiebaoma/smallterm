#ifndef UI_HEALTHANALYSISDIALOG_H
#define UI_HEALTHANALYSISDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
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
        titleLabel->setStyleSheet("QLabel { color: #2c3e50; padding: 10px; }");

        verticalLayout_2->addWidget(titleLabel);

        questionGroupBox = new QGroupBox(questionPage);
        questionGroupBox->setObjectName("questionGroupBox");
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);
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
        questionLabel->setStyleSheet("QLabel { padding: 5px; }");

        verticalLayout_3->addWidget(questionLabel);

        scrollArea = new QScrollArea(questionGroupBox);
        scrollArea->setObjectName("scrollArea");
        scrollArea->setWidgetResizable(true);
        scrollArea->setStyleSheet("QScrollArea { border: none; }");
        scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName("scrollAreaWidgetContents");
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 558, 200));
        verticalLayout_4 = new QVBoxLayout(scrollAreaWidgetContents);
        verticalLayout_4->setObjectName("verticalLayout_4");
        optionsLayout = new QVBoxLayout();
        optionsLayout->setObjectName("optionsLayout");
        optionsLayout->setSpacing(8); // 设置间距
        optionsLayout->setContentsMargins(10, 10, 10, 10);

        verticalLayout_4->addLayout(optionsLayout);
        verticalLayout_4->addStretch();

        scrollArea->setWidget(scrollAreaWidgetContents);

        verticalLayout_3->addWidget(scrollArea);

        verticalLayout_2->addWidget(questionGroupBox);

        navigationWidget = new QWidget(questionPage);
        navigationWidget->setObjectName("navigationWidget");
        horizontalLayout = new QHBoxLayout(navigationWidget);
        horizontalLayout->setObjectName("horizontalLayout");
        prevButton = new QPushButton(navigationWidget);
        prevButton->setObjectName("prevButton");
        prevButton->setMinimumSize(QSize(80, 30));
        prevButton->setStyleSheet("QPushButton { background-color: #95a5a6; color: white; border: none; padding: 8px 16px; border-radius: 4px; }"
                                  "QPushButton:hover { background-color: #7f8c8d; }"
                                  "QPushButton:disabled { background-color: #bdc3c7; }");

        horizontalLayout->addWidget(prevButton);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        nextButton = new QPushButton(navigationWidget);
        nextButton->setObjectName("nextButton");
        nextButton->setMinimumSize(QSize(80, 30));
        nextButton->setStyleSheet("QPushButton { background-color: #3498db; color: white; border: none; padding: 8px 16px; border-radius: 4px; }"
                                  "QPushButton:hover { background-color: #2980b9; }"
                                  "QPushButton:disabled { background-color: #bdc3c7; }");

        horizontalLayout->addWidget(nextButton);

        submitButton = new QPushButton(navigationWidget);
        submitButton->setObjectName("submitButton");
        submitButton->setMinimumSize(QSize(80, 30));
        submitButton->setStyleSheet("QPushButton { background-color: #27ae60; color: white; border: none; padding: 8px 16px; border-radius: 4px; }"
                                    "QPushButton:hover { background-color: #229954; }"
                                    "QPushButton:disabled { background-color: #bdc3c7; }");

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
        resultTitleLabel->setStyleSheet("QLabel { color: #2c3e50; padding: 10px; }");

        verticalLayout_5->addWidget(resultTitleLabel);

        scoreLabel = new QLabel(resultPage);
        scoreLabel->setObjectName("scoreLabel");
        QFont font2;
        font2.setPointSize(16);
        font2.setBold(true);
        scoreLabel->setFont(font2);
        scoreLabel->setAlignment(Qt::AlignCenter);
        scoreLabel->setStyleSheet("QLabel { color: #e74c3c; padding: 10px; }");

        verticalLayout_5->addWidget(scoreLabel);

        adviceTextEdit = new QTextEdit(resultPage);
        adviceTextEdit->setObjectName("adviceTextEdit");
        adviceTextEdit->setFont(font1);
        adviceTextEdit->setReadOnly(true);
        adviceTextEdit->setStyleSheet("QTextEdit { background-color: #f8f9fa; border: 1px solid #dee2e6; border-radius: 4px; padding: 10px; }");

        verticalLayout_5->addWidget(adviceTextEdit);

        closeButton = new QPushButton(resultPage);
        closeButton->setObjectName("closeButton");
        closeButton->setMinimumSize(QSize(100, 35));
        closeButton->setStyleSheet("QPushButton { background-color: #2c3e50; color: white; border: none; padding: 10px 20px; border-radius: 4px; }"
                                   "QPushButton:hover { background-color: #1a252f; }");

        verticalLayout_5->addWidget(closeButton, 0, Qt::AlignRight);

        stackedWidget->addWidget(resultPage);

        verticalLayout->addWidget(stackedWidget);

        retranslateUi(HealthAnalysisDialog);

        stackedWidget->setCurrentIndex(0);

        QMetaObject::connectSlotsByName(HealthAnalysisDialog);
    } // setupUi

    void retranslateUi(QDialog *HealthAnalysisDialog)
    {
        HealthAnalysisDialog->setWindowTitle(QCoreApplication::translate("HealthAnalysisDialog", "\u5065\u5eb7\u5206\u6790\u7cfb\u7edf", nullptr));
        titleLabel->setText(QCoreApplication::translate("HealthAnalysisDialog", "\u5065\u5eb7\u60c5\u51b5\u8c03\u67e5\u95ee\u5377", nullptr));
        questionGroupBox->setTitle(QCoreApplication::translate("HealthAnalysisDialog", "\u95ee\u9898", nullptr));
        questionLabel->setText(QCoreApplication::translate("HealthAnalysisDialog", "\u8bf7\u9009\u62e9\u60a8\u7684\u7b54\u6848\uff1a", nullptr));
        prevButton->setText(QCoreApplication::translate("HealthAnalysisDialog", "\u4e0a\u4e00\u9898", nullptr));
        nextButton->setText(QCoreApplication::translate("HealthAnalysisDialog", "\u4e0b\u4e00\u9898", nullptr));
        submitButton->setText(QCoreApplication::translate("HealthAnalysisDialog", "\u63d0\u4ea4\u7b54\u5377", nullptr));
        resultTitleLabel->setText(QCoreApplication::translate("HealthAnalysisDialog", "\u5065\u5eb7\u5206\u6790\u7ed3\u679c", nullptr));
        scoreLabel->setText(QCoreApplication::translate("HealthAnalysisDialog", "\u60a8\u7684\u5065\u5eb7\u8bc4\u5206\uff1a --/\u5206", nullptr));
        adviceTextEdit->setPlaceholderText(QCoreApplication::translate("HealthAnalysisDialog", "\u6b63\u5728\u83b7\u53d6\u5065\u5eb7\u5efa\u8bae...", nullptr));
        closeButton->setText(QCoreApplication::translate("HealthAnalysisDialog", "\u5173\u95ed", nullptr));
    } // retranslateUi

};

namespace Ui {
class HealthAnalysisDialog: public Ui_HealthAnalysisDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HEALTHANALYSISDIALOG_H
