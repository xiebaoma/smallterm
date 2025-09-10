#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H
#include <QObject>
#include <QString>
#include <QVector>
#include <QMap>
#include <QDateTime>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>

struct FreedomRecord {
    int id;
    QString username;
    int imageId;
    QString difficulty;
    int completionTime;
    QDateTime timestamp;
};

class DatabaseManager : public QObject
{
    Q_OBJECT


public:
    static DatabaseManager* getInstance();
    ~DatabaseManager();
    QString currentUser;
    QString db_path;
    //基本方法
    QString getLocalPath();
    // 用户相关
    bool setUser(const QString username);
    QString getUser();
    void addUserLevel();
    int getUserLevel();
    QSqlDatabase initializeDatabase();
    // 自由模式记录相关
    bool insertFreedomRecord(int imageId, const QString &difficulty, int timeInSeconds);
    QVector<FreedomRecord> getAllFreedomRecords();
    QVector<FreedomRecord> getFreedomRecordsFiltered(int imageIdFilter, const QString &difficultyFilter);
    QMap<int, QString> getImageMap();


private:
    //实现单例模式
    explicit DatabaseManager(QObject *parent = nullptr);
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;
    //数据库初始化


    QString getDatabasePath() const;

    static DatabaseManager* instance;
};



#endif // DATABASEMANAGER_H
