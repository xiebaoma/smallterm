#include "cloudrankingservice.h"
#include <QUrl>
#include <QUrlQuery>

const QString CloudRankingService::SERVER_IP = "8.140.234.142";
const int CloudRankingService::SERVER_PORT = 55000;

CloudRankingService::CloudRankingService(QObject *parent)
    : QObject(parent)
{
    networkManager = new QNetworkAccessManager(this);
}

QString CloudRankingService::getServerUrl() const
{
    return QString("http://%1:%2").arg(SERVER_IP).arg(SERVER_PORT);
}

void CloudRankingService::uploadRecord(const QString &username, const QString &difficulty,
                                       int firstTime, int secondTime, int thirdTime, int totalTime)
{
    QJsonObject json;
    json["action"] = "insert";
    json["username"] = username;
    json["difficulty"] = difficulty;
    json["first_time"] = firstTime;
    json["second_time"] = secondTime;
    json["third_time"] = thirdTime;
    json["total_time"] = totalTime;

    QJsonDocument doc(json);
    QByteArray data = doc.toJson();

    QUrl url(getServerUrl());
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QNetworkReply *reply = networkManager->post(request, data);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        onUploadFinished(reply);
    });
}

void CloudRankingService::queryRecords(const QString &difficulty)
{
    QJsonObject json;
    json["action"] = "query";
    json["difficulty"] = difficulty;

    QJsonDocument doc(json);
    QByteArray data = doc.toJson();

    QUrl url(getServerUrl());
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QNetworkReply *reply = networkManager->post(request, data);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        onQueryFinished(reply);
    });
}

void CloudRankingService::onUploadFinished(QNetworkReply *reply)
{
    if (reply->error() != QNetworkReply::NoError) {
        emit uploadFailed(reply->errorString());
        reply->deleteLater();
        return;
    }

    QByteArray response = reply->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(response);
    QJsonObject obj = doc.object();

    if (obj["status"].toString() == "success") {
        emit uploadSuccess();
    } else {
        emit uploadFailed(obj["message"].toString("上传失败"));
    }

    reply->deleteLater();
}

void CloudRankingService::onQueryFinished(QNetworkReply *reply)
{
    if (reply->error() != QNetworkReply::NoError) {
        emit queryFailed(reply->errorString());
        reply->deleteLater();
        return;
    }

    QByteArray response = reply->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(response);
    QJsonObject obj = doc.object();

    if (obj["status"].toString() != "success") {
        emit queryFailed(obj["message"].toString("查询失败"));
        reply->deleteLater();
        return;
    }

    QVector<CloudRecord> records;
    QJsonArray recordsArray = obj["records"].toArray();

    for (const QJsonValue &value : recordsArray) {
        QJsonObject recordObj = value.toObject();
        CloudRecord record;
        record.username = recordObj["username"].toString();
        record.firstTime = recordObj["first_time"].toInt();
        record.secondTime = recordObj["second_time"].toInt();
        record.thirdTime = recordObj["third_time"].toInt();
        record.totalTime = recordObj["total_time"].toInt();
        record.timestamp = recordObj["timestamp"].toString();
        records.append(record);
    }

    emit querySuccess(records);
    reply->deleteLater();
}

