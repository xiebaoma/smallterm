#ifndef CLOUDRANKINGSERVICE_H
#define CLOUDRANKINGSERVICE_H

#include <QObject>
#include <QString>
#include <QVector>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include <QDebug>

struct CloudRecord {
    QString username;
    int firstTime;
    int secondTime;
    int thirdTime;
    int totalTime;
    QString timestamp;
};

class CloudRankingService : public QObject
{
    Q_OBJECT

public:
    explicit CloudRankingService(QObject *parent = nullptr);
    
    // 上传记录到云服务器
    void uploadRecord(const QString &username, const QString &difficulty, 
                     int firstTime, int secondTime, int thirdTime, int totalTime);
    
    // 从云服务器查询记录
    void queryRecords(const QString &difficulty);

signals:
    void uploadSuccess();
    void uploadFailed(const QString &error);
    void querySuccess(const QVector<CloudRecord> &records);
    void queryFailed(const QString &error);

private slots:
    void onUploadFinished(QNetworkReply *reply);
    void onQueryFinished(QNetworkReply *reply);

private:
    QNetworkAccessManager *networkManager;
    static const QString SERVER_IP;
    static const int SERVER_PORT;
    QString getServerUrl() const;
};

#endif // CLOUDRANKINGSERVICE_H

