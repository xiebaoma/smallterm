#include"databaseManager.h"
#include<qvariant.h>
bool databaseManager::openDatabase(const QString dbname){
    m_database = QSqlDatabase::addDatabase("QSQLITE");
    m_database.setDatabaseName(dbname);
    if(!m_database.open()){
        qDebug()<<"open failure";
        return false;
    }
    qDebug()<<"open success, ready to execute sql query";
    return true;
}
bool databaseManager::insertData(const QString tableName, const QMap<QString, QVariant> &data)
{
    // 检查数据是否为空
    if (data.isEmpty()) {
        qWarning() << "插入数据为空!";
        return false;
    }

    // 准备SQL语句
    QString fields;
    QString placeholders;

    for (auto it = data.constBegin(); it != data.constEnd(); ++it) {
        if (!fields.isEmpty()) {
            fields += ", ";
            placeholders += ", ";
        }
        fields += it.key();
        placeholders += ":" + it.key();
    }

    QString queryStr = QString("INSERT INTO %1 (%2) VALUES (%3)")
                           .arg(tableName, fields, placeholders);

    // 执行插入操作
    QSqlQuery query;
    query.prepare(queryStr);

    // 绑定值
    for (auto it = data.constBegin(); it != data.constEnd(); ++it) {
        query.bindValue(":" + it.key(), it.value());
    }

    if (!query.exec()) {
        qCritical() << "插入数据失败:" << query.lastError().text();
        qCritical() << "SQL语句:" << queryStr;
        return false;
    }

    qDebug() << "数据插入成功,影响行数:" << query.numRowsAffected();
    return true;
}
QString databaseManager::QueryFromtable(QString tabelname,QString id,QString key){
    QSqlQuery query;
    QString sql = QString("select * from %1 where %2 = %3").arg(tabelname).arg(key).arg(id);
    qDebug()<<"test";
    //qDebug()<<query.exec("INSERT INTO student(id,age) VALUES(2,357);");
    qDebug()<<query.exec(sql);
    qDebug()<<query.lastError().text();
    /*while(query.next()){
        int id= query.value(0).toInt();
        int age = query.value(1).toInt();
        qDebug()<<id<<"id"<<age<<"age";
    }*/
    QStringList allRows;
    while (query.next()) {
        // 获取一条记录的所有字段
        QSqlRecord record = query.record();
        QStringList fieldValues;
        for (int i = 0; i < record.count(); ++i) {
            fieldValues.append(record.value(i).toString());
        }
        // 将当前行的字段用"|"连接
        allRows.append(fieldValues.join("|"));
    }

    if (allRows.isEmpty()) {
        qWarning() << "No records found for" << key << "=" << id;
        return QString();
    }

    // 将所有行用":"连接
    return allRows.join(":");

}
QMap<QString,QVariant> databaseManager::makeQmap(const QString &filepath){
    QMap<QString,QVariant> resultmap;
    QFile file(filepath);
    //打开文件，无法打开就报错
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "无法打开文件:" << filepath;
        return resultmap;
    }
    QTextStream in(&file);
    QString line;

    // 逐行读取文件
    while (!in.atEnd()) {
        line = in.readLine().trimmed();

        // 跳过空行和注释行
        if (line.isEmpty() || line.startsWith("----")) {
            continue;
        }

        // 查找分隔符":"
        int separatorIndex = line.indexOf(":");
        if (separatorIndex == -1) {
            qWarning() << "行格式错误，缺少分隔符':':" << line;
            continue;
        }

        // 提取键和值
        QString key = line.left(separatorIndex).trimmed();
        QString value = line.mid(separatorIndex + 1).trimmed();

        // 将值存储到Map中
        resultmap[key] = QVariant(value);
    }


    file.close();
    return resultmap;
}

