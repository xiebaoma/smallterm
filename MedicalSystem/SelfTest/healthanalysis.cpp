#include "healthanalysis.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QNetworkRequest>
#include <QSettings>
#include <QMessageBox>
#include <QDebug>

HealthAnalysis::HealthAnalysis(QObject *parent)
    : QObject(parent)
    , networkManager(new QNetworkAccessManager(this))
{
    initializeQuestions();
    connect(networkManager, &QNetworkAccessManager::finished,
            this, &HealthAnalysis::onApiReplyFinished);
}

HealthAnalysis::~HealthAnalysis()
{
    delete networkManager;
}

void HealthAnalysis::initializeQuestions()
{
    questions.clear();

    // 问题1: 睡眠质量
    HealthQuestion q1;
    q1.questionText = "您每天的睡眠时间大约是？";
    q1.options = QList<QuestionOption>{  // 修改：使用QList初始化
        {"少于6小时", 1},
        {"6-7小时", 3},
        {"7-8小时", 5},
        {"8小时以上", 4}
    };
    questions.append(q1);

    // 问题2: 饮食习惯
    HealthQuestion q2;
    q2.questionText = "您的饮食习惯如何？";
    q2.options = QList<QuestionOption>{
        {"经常外卖/快餐", 1},
        {"饮食不规律", 2},
        {"基本规律，但营养不均衡", 3},
        {"规律且营养均衡", 5}
    };
    questions.append(q2);

    // 问题3: 运动频率
    HealthQuestion q3;
    q3.questionText = "您每周的运动频率是？";
    q3.options = QList<QuestionOption>{
        {"几乎不运动", 1},
        {"1-2次", 3},
        {"3-4次", 4},
        {"5次及以上", 5}
    };
    questions.append(q3);

    // 问题4: 压力水平
    HealthQuestion q4;
    q4.questionText = "您最近的压力水平如何？";
    q4.options = QList<QuestionOption>{
        {"非常大", 1},
        {"比较大", 2},
        {"一般", 3},
        {"较小", 4},
        {"几乎没有压力", 5}
    };
    questions.append(q4);

    // 问题5: 吸烟饮酒
    HealthQuestion q5;
    q5.questionText = "您的吸烟饮酒情况？";
    q5.options = QList<QuestionOption>{
        {"吸烟又饮酒", 1},
        {"只吸烟", 2},
        {"只饮酒", 3},
        {"都不", 5}
    };
    questions.append(q5);

    // 问题6: 体重状况
    HealthQuestion q6;
    q6.questionText = "您的体重状况？";
    q6.options = QList<QuestionOption>{
        {"严重肥胖(BMI≥30)", 1},
        {"轻度肥胖(BMI 28-29.9)", 2},
        {"超重(BMI 24-27.9)", 3},
        {"正常(BMI 18.5-23.9)", 5},
        {"偏瘦(BMI<18.5)", 4}
    };
    questions.append(q6);

    // 问题7: 饮水习惯
    HealthQuestion q7;
    q7.questionText = "您每天的饮水量？";
    q7.options = QList<QuestionOption>{
        {"少于1升", 1},
        {"1-1.5升", 3},
        {"1.5-2升", 4},
        {"2升以上", 5}
    };
    questions.append(q7);

    // 问题8: 工作性质
    HealthQuestion q8;
    q8.questionText = "您的工作性质？";
    q8.options = QList<QuestionOption>{
        {"久坐办公", 2},
        {"体力劳动", 4},
        {"需要站立工作", 3},
        {"经常走动", 4},
        {"居家办公", 3}
    };
    questions.append(q8);

    // 问题9: 慢性疾病
    HealthQuestion q9;
    q9.questionText = "您是否有慢性疾病？";
    q9.options = QList<QuestionOption>{
        {"有多种慢性病", 1},
        {"有一种慢性病", 2},
        {"没有慢性病", 5},
        {"不清楚", 3}
    };
    questions.append(q9);

    // 问题10: 心理健康
    HealthQuestion q10;
    q10.questionText = "您的情绪状态如何？";
    q10.options = QList<QuestionOption>{
        {"经常焦虑/抑郁", 1},
        {"偶尔焦虑", 3},
        {"基本稳定", 4},
        {"非常积极乐观", 5}
    };
    questions.append(q10);
}

QList<HealthQuestion> HealthAnalysis::getQuestions() const  // 修改：返回类型
{
    return questions;
}

int HealthAnalysis::calculateScore(const QList<int> &selectedOptions)  // 修改：参数类型
{
    if (selectedOptions.size() != questions.size()) {
        return -1;
    }

    int totalScore = 0;
    for (int i = 0; i < selectedOptions.size(); ++i) {
        if (selectedOptions[i] >= 0 && selectedOptions[i] < questions[i].options.size()) {
            totalScore += questions[i].options[selectedOptions[i]].score;
        }
    }

    return totalScore;
}

void HealthAnalysis::fetchHealthAdvice(int score, const QList<int> &answers)  // 修改：参数类型
{
    QSettings settings;
    QString apiKey = settings.value("deepseek/api_key", "sk-4e1af954941b41c69cd68e370099e2e4").toString();

    // 如果没有API密钥，使用本地建议
    if (apiKey.isEmpty()) {
        lastAdvice = getLocalAdvice(score);
        emit adviceReady(lastAdvice);
        return;
    }

    QNetworkRequest request(QUrl("https://api.deepseek.com/v1/chat/completions"));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", QString("Bearer %1").arg(apiKey).toUtf8());

    QJsonObject systemMessage;
    systemMessage["role"] = "system";
    systemMessage["content"] = "你是一名专业的健康顾问，用中文回答，提供具体可行的健康建议。";

    QJsonObject userMessage;
    userMessage["role"] = "user";
    userMessage["content"] = QString("健康评分：%1/50分\n回答详情：%2\n请提供专业的健康建议：")
                                 .arg(score).arg(formatAnswersForAPI(answers));

    QJsonArray messages;
    messages.append(systemMessage);
    messages.append(userMessage);

    QJsonObject data;
    data["model"] = "deepseek-chat";
    data["messages"] = messages;
    data["max_tokens"] = 800;
    data["temperature"] = 0.7;

    QJsonDocument doc(data);
    QByteArray jsonData = doc.toJson();

    qDebug() << "Sending request to DeepSeek API...";
    networkManager->post(request, jsonData);
}

QString HealthAnalysis::formatAnswersForAPI(const QList<int> &answers)  // 修改：参数类型
{
    QStringList answerDetails;
    for (int i = 0; i < answers.size() && i < questions.size(); ++i) {
        if (answers[i] >= 0 && answers[i] < questions[i].options.size()) {
            answerDetails.append(QString("问题%1: %2 - 选择: %3")
                                     .arg(i + 1)
                                     .arg(questions[i].questionText)
                                     .arg(questions[i].options[answers[i]].text));
        }
    }
    return answerDetails.join("; ");
}

QString HealthAnalysis::getLocalAdvice(int score)
{
    if (score >= 45) {
        return "👍 优秀！您的健康状况非常好！\n\n"
               "保持建议：\n"
               "• 继续保持良好的生活习惯\n"
               "• 定期进行健康检查\n"
               "• 保持积极的心态\n"
               "• 适量运动，均衡饮食";
    }
    else if (score >= 35) {
        return "✅ 良好！您的健康状况不错。\n\n"
               "改善建议：\n"
               "• 注意作息规律，保证充足睡眠\n"
               "• 增加运动频率\n"
               "• 饮食更加均衡\n"
               "• 学会压力管理";
    }
    else if (score >= 25) {
        return "⚠️ 一般！需要关注健康问题。\n\n"
               "重要建议：\n"
               "• 改善睡眠质量\n"
               "• 建立规律的运动习惯\n"
               "• 调整饮食结构\n"
               "• 减少压力源\n"
               "• 建议咨询专业医生";
    }
    else {
        return "❌ 需要重视！健康状况有待改善。\n\n"
               "紧急建议：\n"
               "• 立即改善生活习惯\n"
               "• 增加有氧运动\n"
               "• 均衡营养摄入\n"
               "• 管理情绪压力\n"
               "• 强烈建议咨询专业医生进行详细检查";
    }
}

void HealthAnalysis::onApiReplyFinished(QNetworkReply *reply)
{
    if (reply->error() != QNetworkReply::NoError) {
        QByteArray responseData = reply->readAll();
        QString errorDetails = QString("网络错误: %1\n响应: %2")
                                   .arg(reply->errorString())
                                   .arg(QString::fromUtf8(responseData));

        qDebug() << "API Error:" << errorDetails;

        // 使用本地建议作为备用
        emit apiError(errorDetails);
        reply->deleteLater();
        return;
    }

    QByteArray response = reply->readAll();
    qDebug() << "API Response:" << response;

    QJsonDocument doc = QJsonDocument::fromJson(response);

    if (doc.isNull()) {
        emit apiError("API返回数据格式错误");
        reply->deleteLater();
        return;
    }

    QJsonObject json = doc.object();

    if (json.contains("error")) {
        QJsonObject errorObj = json["error"].toObject();
        QString errorMsg = errorObj.contains("message") ?
                               errorObj["message"].toString() : "未知API错误";
        emit apiError(QString("API错误: %1").arg(errorMsg));
    }
    else if (json.contains("choices")) {
        QJsonArray choices = json["choices"].toArray();
        if (!choices.isEmpty()) {
            QJsonObject choice = choices[0].toObject();
            if (choice.contains("message")) {
                QJsonObject message = choice["message"].toObject();
                if (message.contains("content")) {
                    lastAdvice = message["content"].toString();
                    emit adviceReady(lastAdvice);
                } else {
                    emit apiError("API返回缺少content字段");
                }
            } else {
                emit apiError("API返回缺少message字段");
            }
        } else {
            emit apiError("API返回的choices数组为空");
        }
    } else {
        emit apiError("API返回格式无法识别");
    }

    reply->deleteLater();
}

QString HealthAnalysis::getAdvice() const
{
    return lastAdvice;
}
