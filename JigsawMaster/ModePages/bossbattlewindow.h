#ifndef BOSSBATTLEWINDOW_H
#define BOSSBATTLEWINDOW_H

#include <QWidget>
#include <QProgressBar>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTimer>

class BossBattleWindow : public QWidget
{
    Q_OBJECT
public:
    explicit BossBattleWindow(QWidget *parent = nullptr);
    ~BossBattleWindow();

    void startCountdown(int initialSeconds = 50);
    void stopCountdown();
    void setBossHP(int percent);
    void addBonusSeconds(int addSeconds); // 增加倒计时（不超过上限）

signals:
    void playerHPZero();

private slots:
    void onTick();

private:
    QProgressBar *playerHpBar;
    QProgressBar *bossHpBar;
    QLabel *playerLabel;
    QLabel *bossLabel;
    QTimer *timer;
    int maxCapSeconds;      // 满血对应的最大秒数（80s）
    int remainingSeconds;   // 当前剩余秒数
};

#endif // BOSSBATTLEWINDOW_H


