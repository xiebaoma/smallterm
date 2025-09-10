#include "progressmanager.h"
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>

static const char* kFileName = "progress.json";

QString ProgressManager::progressFilePath()
{
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir d(dir);
    if (!d.exists()) {
        d.mkpath(".");
    }
    return d.filePath(kFileName);
}

int ProgressManager::loadUnlockedLevel()
{
    const QString path = progressFilePath();
    QFile f(path);
    if (!f.exists()) {
        return 1;
    }
    if (!f.open(QIODevice::ReadOnly)) {
        return 1;
    }
    const QByteArray data = f.readAll();
    f.close();
    QJsonParseError err;
    QJsonDocument doc = QJsonDocument::fromJson(data, &err);
    if (err.error != QJsonParseError::NoError || !doc.isObject()) {
        return 1;
    }
    QJsonObject obj = doc.object();
    int level = obj.value("unlockedLevel").toInt(1);
    if (level < 1) level = 1;
    return level;
}

bool ProgressManager::saveUnlockedLevel(int level)
{
    if (level < 1) level = 1;
    QJsonObject obj;
    obj.insert("unlockedLevel", level);
    QJsonDocument doc(obj);
    const QByteArray data = doc.toJson(QJsonDocument::Compact);
    const QString path = progressFilePath();
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return false;
    }
    const qint64 n = f.write(data);
    f.close();
    return n == data.size();
}

bool ProgressManager::reset()
{
    const QString path = progressFilePath();
    QFile f(path);
    if (f.exists()) {
        if (!f.remove()) {
            // 若删除失败，仍尝试写入初始值
            return saveUnlockedLevel(1);
        }
    }
    return true;
}


