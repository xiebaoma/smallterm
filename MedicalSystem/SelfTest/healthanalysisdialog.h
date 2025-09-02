#ifndef HEALTHANALYSISDIALOG_H
#define HEALTHANALYSISDIALOG_H

#include <QDialog>
#include <QButtonGroup>
#include <QList>  // 修改：添加QList头文件
#include "healthanalysis.h"

namespace Ui {
class HealthAnalysisDialog;
}

class HealthAnalysisDialog : public QDialog
{
    Q_OBJECT

public:
    explicit HealthAnalysisDialog(QWidget *parent = nullptr);
    ~HealthAnalysisDialog();

private slots:
    void onNextButtonClicked();
    void onPrevButtonClicked();
    void onSubmitButtonClicked();
    void onAdviceReady(const QString &advice);
    void onApiError(const QString &errorMessage);

private:
    Ui::HealthAnalysisDialog *ui;
    HealthAnalysis *healthAnalysis;
    QList<int> userAnswers;  // 修改：QVector → QList
    int currentQuestionIndex;
    QButtonGroup *optionGroup;

    void showQuestion(int index);
    void updateNavigationButtons();
    void cleanupOptions();
};

#endif // HEALTHANALYSISDIALOG_H
