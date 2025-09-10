#include"databaseManager.h"
#include<QDir>
DatabaseManager* DatabaseManager::instance = nullptr;

DatabaseManager* DatabaseManager::getInstance()
{
    if (!instance) {
        instance = new DatabaseManager();
    }
    return instance;
}
DatabaseManager::DatabaseManager(QObject *parent)
    : QObject(parent)
{
}
DatabaseManager::~DatabaseManager()
{

}
QString DatabaseManager::getLocalPath(){
    QString path = QDir::currentPath();
    QDir dirsum(path);
    dirsum.cdUp();
    dirsum.cdUp();
    QString method4 = dirsum.path();
}
QSqlDatabase DatabaseManager::initializeDatabase(){
    QSqlDatabase test;
    test.addDatabase("QSQLITE");
    test.setDatabaseName(db_path);
    if(!test.open()){
        qDebug()<<"open failure";

    }
    return test;
}
bool DatabaseManager::setUser(const QString username){
    QSqlDatabase test = initializeDatabase();
    QSqlQuery checkQuery;
    checkQuery.prepare("SELECT COUNT(*) FROM users WHERE username = :username");
    checkQuery.bindValue(":username", username);
    if (!checkQuery.exec()) {
        qDebug() << "检查用户名失败:" << checkQuery.lastError();
        test.close();
        return false;
    }

    checkQuery.next();
    if (checkQuery.value(0).toInt() > 0) {
        qDebug() << "用户名已存在:" << username;
        test.close();
        return false;
    }
    QSqlQuery insertQuery;
    insertQuery.prepare("INSERT INTO users (username, created_at) VALUES (:username, :created_at)");
    QDateTime currentDateTime = QDateTime::currentDateTime();
    QString currentDateTime_string=currentDateTime.toString("yyyy-MM-dd hh:mm:ss");
    insertQuery.bindValue(":username", username);
    insertQuery.bindValue("created_at",currentDateTime_string);

    if (!insertQuery.exec()) {
        qDebug() << "插入用户失败:" << insertQuery.lastError();
        return false;
    }

    qDebug() << "用户插入成功:" << username;
    test.close();
    currentUser = username;
    return true;

}
QString DatabaseManager::getUser(){
    return currentUser;
}
int DatabaseManager::getUserLevel(){
    QString username = currentUser;
    QSqlDatabase test = initializeDatabase();
    QSqlQuery selectQuery(test);
    selectQuery.prepare("SELECT level_now FROM users WHERE username = :username");
    selectQuery.bindValue(":username", username);

    if (!selectQuery.exec()) {
        qDebug() << "查询用户等级失败:" << selectQuery.lastError();
        test.close();
        return false;
    }

    if (!selectQuery.next()) {
        qDebug() << "未找到用户:" << username;
        test.close();
        return false;
    }

    int currentLevel = selectQuery.value(0).toInt();
    return currentLevel;
    test.close();
}
void DatabaseManager::addUserLevel(){
    QString username = currentUser;
    int currentLevel = getUserLevel();
    QSqlDatabase test = initializeDatabase();
    QSqlQuery updateQuery(test);
    updateQuery.prepare("UPDATE users SET level_now = :newLevel WHERE username = :username");
    updateQuery.bindValue(":newLevel", currentLevel + 1);
    updateQuery.bindValue(":username", username);
    if (!updateQuery.exec()) {
        qDebug() << "更新用户等级失败:" << updateQuery.lastError();
    }
    test.close();
}
bool DatabaseManager::insertFreedomRecord(int imageId, const QString &difficulty, int timeInSeconds)
{
    if (currentUser.isEmpty() || imageId <= 0 || difficulty.isEmpty() || timeInSeconds <= 0) {
        qWarning() << "Invalid parameters for insertFreedomRecord";
        return false;
    }



    QSqlQuery query;
    query.prepare("INSERT INTO freedom_records (username, image_id, difficulty, completion_time) "
                  "VALUES (:username, :image_id, :difficulty, :completion_time)");
    query.bindValue(":username", currentUser);
    query.bindValue(":image_id", imageId);
    query.bindValue(":difficulty", difficulty);
    query.bindValue(":completion_time", timeInSeconds);

    if (!query.exec()) {
        qWarning() << "Insert freedom record failed:" << query.lastError();
        return false;
    }

    qDebug() << "Freedom record inserted successfully for user:" << currentUser;
    return true;
}

QVector<FreedomRecord> DatabaseManager::getAllFreedomRecords()
{
    return getFreedomRecordsFiltered(0, "");
}

QVector<FreedomRecord> DatabaseManager::getFreedomRecordsFiltered(int imageIdFilter, const QString &difficultyFilter)
{
    QVector<FreedomRecord> records;

    QString sql = "SELECT id, username, image_id, difficulty, completion_time, timestamp "
                  "FROM freedom_records WHERE 1=1";

    if (imageIdFilter > 0) {
        sql += " AND image_id = :image_id";
    }
    if (!difficultyFilter.isEmpty()) {
        sql += " AND difficulty = :difficulty";
    }
    sql += " ORDER BY timestamp DESC";

    QSqlQuery query;
    query.prepare(sql);

    if (imageIdFilter > 0) {
        query.bindValue(":image_id", imageIdFilter);
    }
    if (!difficultyFilter.isEmpty()) {
        query.bindValue(":difficulty", difficultyFilter);
    }

    if (!query.exec()) {
        qWarning() << "Get freedom records failed:" << query.lastError();
        return records;
    }

    while (query.next()) {
        FreedomRecord record;
        record.id = query.value(0).toInt();
        record.username = query.value(1).toString();
        record.imageId = query.value(2).toInt();
        record.difficulty = query.value(3).toString();
        record.completionTime = query.value(4).toInt();
        record.timestamp = query.value(5).toDateTime();

        records.append(record);
    }

    return records;
}

QMap<int, QString> DatabaseManager::getImageMap()
{
    QMap<int, QString> imageMap;

    // 这里硬编码图片映射，你可以根据需要从数据库或配置文件读取
    imageMap.insert(1, "船");
    imageMap.insert(2, "缆车");
    imageMap.insert(3, "海岸");
    imageMap.insert(4, "鹅卵石沙滩");
    imageMap.insert(5, "鹰");
    imageMap.insert(6, "火烈鸟");
    imageMap.insert(7, "男人");

    return imageMap;
}
