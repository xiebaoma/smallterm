#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H
#include<QSqlDatabase>
#include<QDebug>
#include<QVariant>
#include<QVariantMap>
#include<QSqlQuery>
#include<QSqlError>
#include<QString>
#include<string>
#include<QSqlRecord>
#include<QMap>
#include<QFile>
class databaseManager{
    QSqlDatabase m_database;
public:
    bool openDatabase(const QString dbname);
    bool insertData(const QString tableName, const QMap<QString, QVariant> &data);
    QString QueryFromtable(QString tablename,QString id,QString key);
    QMap<QString,QVariant> makeQmap (const QString &filename);
#endif // DATABASEMANAGER_H
};
