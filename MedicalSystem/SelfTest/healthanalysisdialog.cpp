#include "healthanalysisdialog.h"
#include "ui_healthanalysisdialog.h"
#include <QRadioButton>
#include <QMessageBox>
#include <QScrollBar>
#include <QDebug>
#include <QLayoutItem>

HealthAnalysisDialog::HealthAnalysisDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::HealthAnalysisDialog)
    , healthAnalysis(new HealthAnalysis(this))
    , currentQuestionIndex(0)
    , optionGroup(new QButtonGroup(this))
{
    ui->setupUi(this);

    // 设置对话框属性
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    setModal(true);

    // 初始化按钮组，不设置父对象
    optionGroup->setExclusive(true);

    // 连接信号槽
    connect(ui->nextButton, &QPushButton::clicked, this, &HealthAnalysisDialog::onNextButtonClicked);
    connect(ui->prevButton, &QPushButton::clicked, this, &HealthAnalysisDialog::onPrevButtonClicked);
    connect(ui->submitButton, &QPushButton::clicked, this, &HealthAnalysisDialog::onSubmitButtonClicked);
    connect(ui->closeButton, &QPushButton::clicked, this, &HealthAnalysisDialog::accept);

    // 使用Qt5连接语法避免问题
    connect(healthAnalysis, &HealthAnalysis::adviceReady, this, &HealthAnalysisDialog::onAdviceReady);
    connect(healthAnalysis, &HealthAnalysis::apiError, this, &HealthAnalysisDialog::onApiError);

    // 初始化用户答案
    int questionCount = healthAnalysis->getQuestions().size();
    userAnswers.clear();
    for (int i = 0; i < questionCount; ++i) {
        userAnswers.append(-1);
    }

    // 显示第一个问题
    showQuestion(0);
}

HealthAnalysisDialog::~HealthAnalysisDialog()
{
    // 安全清理
    cleanupOptions();
    delete optionGroup;
    delete ui;
}

void HealthAnalysisDialog::cleanupOptions()
{
    // 安全清理选项按钮
    QList<QAbstractButton*> buttons = optionGroup->buttons();
    for (QAbstractButton* button : buttons) {
        optionGroup->removeButton(button);
        // 不要在这里删除button，因为布局会管理它们
    }

    // 清理布局中的项目
    if (ui->optionsLayout) {
        QLayoutItem* item;
        while ((item = ui->optionsLayout->takeAt(0)) != nullptr) {
            if (item->widget()) {
                item->widget()->deleteLater();
            }
            delete item;
        }
    }
}

void HealthAnalysisDialog::showQuestion(int index)
{
    QList<HealthQuestion> questions = healthAnalysis->getQuestions();
    if (index < 0 || index >= questions.size()) {
        qWarning() << "Invalid question index:" << index;
        return;
    }

    currentQuestionIndex = index;
    const HealthQuestion &question = questions[index];

    // 更新问题文本
    ui->questionLabel->setText(QString("问题 %1/%2\n%3")
                                   .arg(index + 1)
                                   .arg(questions.size())
                                   .arg(question.questionText));
    qDebug() << "Showing question" << index << "with" << question.options.size() << "options";

    // 清理现有选项
    cleanupOptions();

    // 添加新选项
    for (int i = 0; i < question.options.size(); ++i) {
        qDebug() << "Creating option" << i << ":" << question.options[i].text;
        QRadioButton *radio = new QRadioButton(question.options[i].text, this);

        // 设置样式
        radio->setStyleSheet(
            "QRadioButton {"
            "    font-size: 12px;"
            "    padding: 12px;"
            "    margin: 4px;"
            "    spacing: 10px;"
            "    background-color: #f8f9fa;"
            "    border-radius: 6px;"
            "}"
            "QRadioButton:hover {"
            "    background-color: #e9ecef;"
            "}"
            "QRadioButton::indicator {"
            "    width: 18px;"
            "    height: 18px;"
            "}"
            "QRadioButton::indicator:checked {"
            "    background-color: #007bff;"
            "    border: 2px solid #007bff;"
            "}"
            );

        // 设置尺寸策略，确保正确显示
        radio->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

        ui->optionsLayout->addWidget(radio);
        optionGroup->addButton(radio, i);

        // 恢复之前的选择
        if (userAnswers[index] == i) {
            radio->setChecked(true);
        }

        // 确保按钮可见
        radio->show();
    }

    // 添加弹性空间
    ui->optionsLayout->addStretch();

    // 强制更新布局
    ui->optionsLayout->update();
    ui->scrollArea->viewport()->update();

    updateNavigationButtons();
}

void HealthAnalysisDialog::updateNavigationButtons()
{
    int totalQuestions = healthAnalysis->getQuestions().size();
    ui->prevButton->setEnabled(currentQuestionIndex > 0);
    ui->nextButton->setEnabled(currentQuestionIndex < totalQuestions - 1);
    ui->submitButton->setEnabled(currentQuestionIndex == totalQuestions - 1);

    // 更新按钮文本提示
    if (currentQuestionIndex == totalQuestions - 1) {
        ui->nextButton->setText("最后一题");
        ui->nextButton->setEnabled(false);
    } else {
        ui->nextButton->setText("下一题");
    }
}

void HealthAnalysisDialog::onNextButtonClicked()
{
    // 保存当前选择
    if (optionGroup->checkedButton()) {
        userAnswers[currentQuestionIndex] = optionGroup->checkedId();
        qDebug() << "Saved answer for question" << currentQuestionIndex << ":" << optionGroup->checkedId();
    }

    // 显示下一题
    showQuestion(currentQuestionIndex + 1);
}

void HealthAnalysisDialog::onPrevButtonClicked()
{
    // 保存当前选择
    if (optionGroup->checkedButton()) {
        userAnswers[currentQuestionIndex] = optionGroup->checkedId();
        qDebug() << "Saved answer for question" << currentQuestionIndex << ":" << optionGroup->checkedId();
    }

    // 显示上一题
    showQuestion(currentQuestionIndex - 1);
}

void HealthAnalysisDialog::onSubmitButtonClicked()
{
    // 保存最后的选择
    if (optionGroup->checkedButton()) {
        userAnswers[currentQuestionIndex] = optionGroup->checkedId();
        qDebug() << "Saved answer for question" << currentQuestionIndex << ":" << optionGroup->checkedId();
    }

    // 检查是否所有问题都回答了
    for (int i = 0; i < userAnswers.size(); ++i) {
        if (userAnswers[i] == -1) {
            QMessageBox::warning(this, "提示",
                                 QString("请先回答问题 %1\n\n问题: %2")
                                     .arg(i + 1)
                                     .arg(healthAnalysis->getQuestions()[i].questionText));
            showQuestion(i);
            return;
        }
    }

    // 计算分数
    int score = healthAnalysis->calculateScore(userAnswers);

    if (score == -1) {
        QMessageBox::critical(this, "错误", "计算分数时发生错误");
        return;
    }

    // 切换到结果页面
    ui->stackedWidget->setCurrentIndex(1);
    ui->scoreLabel->setText(QString("您的健康评分: %1/50分").arg(score));

    // 禁用提交按钮避免重复提交
    ui->submitButton->setEnabled(false);

    // 获取建议
    ui->adviceTextEdit->setText("正在分析您的健康情况，请稍候...");
    healthAnalysis->fetchHealthAdvice(score, userAnswers);
}

void HealthAnalysisDialog::onAdviceReady(const QString &advice)
{
    ui->adviceTextEdit->setText(advice);
    ui->adviceTextEdit->verticalScrollBar()->setValue(0);
    ui->submitButton->setEnabled(true); // 重新启用按钮
}

void HealthAnalysisDialog::onApiError(const QString &errorMessage)
{
    qWarning() << "API Error:" << errorMessage;

    // 计算本地建议作为备用
    int score = healthAnalysis->calculateScore(userAnswers);
    QString localAdvice = QString("健康评分: %1/50分\n\n").arg(score);

    if (score >= 40) {
        localAdvice += "✅ 您的健康状况良好！\n\n保持建议：\n• 继续保持规律作息\n• 均衡饮食\n• 适量运动\n• 定期体检";
    } else if (score >= 30) {
        localAdvice += "⚠️ 健康状况一般\n\n改善建议：\n• 注意睡眠质量\n• 增加运动频率\n• 改善饮食习惯\n• 学会压力管理";
    } else {
        localAdvice += "❌ 需要关注健康问题\n\n重要建议：\n• 立即改善生活习惯\n• 咨询专业医生\n• 制定健康计划\n• 定期监测";
    }

    localAdvice += "\n\n注: " + errorMessage;

    ui->adviceTextEdit->setText(localAdvice);
    ui->submitButton->setEnabled(true); // 重新启用按钮
}
