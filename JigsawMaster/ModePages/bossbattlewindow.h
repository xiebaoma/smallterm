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

    void startCountdown(int totalSeconds = 250);
    void stopCountdown();
    void setBossHP(int percent);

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
    int totalSeconds;
    int elapsedSeconds;
};

#endif // BOSSBATTLEWINDOW_H


