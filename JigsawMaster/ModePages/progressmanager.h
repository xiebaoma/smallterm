#ifndef PROGRESSMANAGER_H
#define PROGRESSMANAGER_H

#include <QString>

class ProgressManager
{
public:
    // 读取已解锁的最大关卡（至少为1）。若无文件或损坏，返回1
    static int loadUnlockedLevel();

    // 保存已解锁的最大关卡（小于1时按1保存）
    static bool saveUnlockedLevel(int level);

    // 重置本地记录到初始状态（1关）
    static bool reset();

private:
    static QString progressFilePath();
};

#endif // PROGRESSMANAGER_H


