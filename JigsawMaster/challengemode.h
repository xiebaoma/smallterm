#ifndef CHALLENGEMODE_H
#define CHALLENGEMODE_H

#include <QMainWindow>

namespace Ui {
class ChallengeMode;
}

class ChallengeMode : public QMainWindow
{
    Q_OBJECT

public:
    explicit ChallengeMode(QWidget *parent = nullptr);
    ~ChallengeMode();

private slots:
    void onChapterCompleted(int chapterNumber);

private:
    Ui::ChallengeMode *ui;
    int unlockedLevelCount = 1;   // 已解锁的最大关卡（从1开始），启动时从JSON加载
    bool levelOpen = false;       // 是否已有关卡窗口打开
    void updateButtons();         // 根据解锁进度与打开状态刷新按钮可用性
    void loadProgress();
    void saveProgress();
    void resetProgress();
};

#endif // CHALLENGEMODE_H
