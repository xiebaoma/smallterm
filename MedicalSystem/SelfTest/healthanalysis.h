#ifndef HEALTHANALYSIS_H
#define HEALTHANALYSIS_H

#include <QObject>
#include <QList>  // 修改：使用QList替代QVector
#include <QString>
#include <QNetworkAccessManager>
#include <QNetworkReply>

// 问题选项结构
struct QuestionOption {
    QString text;
    int score;
};

// 问题结构
struct HealthQuestion {
    QString questionText;
    QList<QuestionOption> options;  // 修改：QVector → QList
};

class HealthAnalysis : public QObject
{
    Q_OBJECT

public:
    explicit HealthAnalysis(QObject *parent = nullptr);
    ~HealthAnalysis();

    // 获取问题列表
    QList<HealthQuestion> getQuestions() const;  // 修改：QVector → QList

    // 提交答案并计算分数
    int calculateScore(const QList<int> &selectedOptions);  // 修改：QVector → QList

    // 通过DeepSeek API获取健康建议
    void fetchHealthAdvice(int score, const QList<int> &answers);  // 修改：QVector → QList

    // 获取最后的建议
    QString getAdvice() const;

signals:
    void adviceReady(const QString &advice);
    void apiError(const QString &errorMessage);

private slots:
    void onApiReplyFinished(QNetworkReply *reply);

private:
    QList<HealthQuestion> questions;  // 修改：QVector → QList
    QString lastAdvice;
    QNetworkAccessManager *networkManager;

    void initializeQuestions();
    QString formatAnswersForAPI(const QList<int> &answers);  // 修改：QVector → QList
    QString getLocalAdvice(int score);  // 添加本地建议备用方案
};

#endif // HEALTHANALYSIS_H
