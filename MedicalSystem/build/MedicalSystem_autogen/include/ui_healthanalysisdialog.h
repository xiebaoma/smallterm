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
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_HealthAnalysisDialog
{
public:

    void setupUi(QWidget *HealthAnalysisDialog)
    {
        if (HealthAnalysisDialog->objectName().isEmpty())
            HealthAnalysisDialog->setObjectName("HealthAnalysisDialog");
        HealthAnalysisDialog->resize(400, 300);

        retranslateUi(HealthAnalysisDialog);

        QMetaObject::connectSlotsByName(HealthAnalysisDialog);
    } // setupUi

    void retranslateUi(QWidget *HealthAnalysisDialog)
    {
        HealthAnalysisDialog->setWindowTitle(QCoreApplication::translate("HealthAnalysisDialog", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class HealthAnalysisDialog: public Ui_HealthAnalysisDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HEALTHANALYSISDIALOG_H
