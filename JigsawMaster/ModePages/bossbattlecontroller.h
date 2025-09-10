#ifndef BOSSBATTLECONTROLLER_H
#define BOSSBATTLECONTROLLER_H

#include <QObject>
#include <QPointer>
#include <QMainWindow>

class BossBattleWindow;

class BossBattleController : public QObject
{
    Q_OBJECT
public:
    explicit BossBattleController(QObject *parent = nullptr);
    ~BossBattleController();

    void start();

signals:
    void battleWon();
    void battleLost();

private:
    void startOneRound();
    void handleRoundFinished();

    QPointer<BossBattleWindow> hud;
    QPointer<QMainWindow> jigsaw;
    int bossHpPercent; // 100 -> 0, 每轮-20
    int finishedRounds; // 0..5
};

#endif // BOSSBATTLECONTROLLER_H


