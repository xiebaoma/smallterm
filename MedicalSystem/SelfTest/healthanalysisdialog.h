#ifndef HEALTHANALYSISDIALOG_H
#define HEALTHANALYSISDIALOG_H

#include <QDialog>
#include <QButtonGroup>
#include <QList>
#include "healthanalysis.h"

// 修改：使用Ui命名空间中的类（由uic工具从.ui文件生成）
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
    // 修改：移除自动连接的槽函数前缀"on_"，改为手动连接
    void onNextButtonClicked();
    void onPrevButtonClicked();
    void onSubmitButtonClicked();
    void onCloseButtonClicked();  // 新增：关闭按钮的槽函数
    void onAdviceReady(const QString &advice);
    void onApiError(const QString &errorMessage);

private:
    Ui::HealthAnalysisDialog *ui;  // 修改：使用Ui命名空间中的指针
    HealthAnalysis *healthAnalysis;
    QList<int> userAnswers;
    int currentQuestionIndex;
    QButtonGroup *optionGroup;

    void showQuestion(int index);
    void updateNavigationButtons();
    void cleanupOptions();
};

#endif // HEALTHANALYSISDIALOG_H
