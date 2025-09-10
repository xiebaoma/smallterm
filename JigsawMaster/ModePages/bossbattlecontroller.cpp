#include "bossbattlecontroller.h"
#include "bossbattlewindow.h"
#include "../JigsawPages/jigsaw33.h"
#include <QMessageBox>
#include <QGuiApplication>
#include <QScreen>

BossBattleController::BossBattleController(QObject *parent)
    : QObject(parent)
    , hud(nullptr)
    , jigsaw(nullptr)
    , bossHpPercent(100)
    , finishedRounds(0)
{
}

BossBattleController::~BossBattleController() {}

void BossBattleController::start()
{
    if (!hud) {
        hud = new BossBattleWindow();
    }
    hud->setAttribute(Qt::WA_DeleteOnClose);
    hud->setBossHP(bossHpPercent);
    QObject::connect(hud, &BossBattleWindow::playerHPZero, this, [this]() {
        if (jigsaw) {
            jigsaw->close();
        }
        QMessageBox::warning(nullptr, "失败", "时间耗尽，挑战失败！");
        emit battleLost();
    });
    hud->show();
    // 将 HUD 放在屏幕左上角留边距
    if (QScreen *screen = QGuiApplication::primaryScreen()) {
        const QRect rect = screen->availableGeometry();
        const int margin = 20;
        hud->move(rect.x() + margin, rect.y() + margin);
    }
    hud->startCountdown(250);

    startOneRound();
}

void BossBattleController::startOneRound()
{
    if (jigsaw) {
        jigsaw->deleteLater();
        jigsaw = nullptr;
    }
    jigsaw = new Jigsaw33("://images/images/wallpiece.jpg");
    jigsaw->setAttribute(Qt::WA_DeleteOnClose);
    QObject::connect(jigsaw, &Jigsaw33::sendTime, this, [this](QString){
        handleRoundFinished();
    });
    QObject::connect(jigsaw, &QObject::destroyed, this, [this](){
        // 窗口关闭时，如果未因胜利或失败而关闭，不处理
    });
    jigsaw->show();
    // 将拼图窗口放在屏幕右上角留边距
    if (QScreen *screen = QGuiApplication::primaryScreen()) {
        const QRect rect = screen->availableGeometry();
        const int margin = 20;
        const QSize sz = jigsaw->frameGeometry().size();
        const int x = rect.right() - sz.width() - margin;
        const int y = rect.y() + margin;
        jigsaw->move(x, y);
    }
}

void BossBattleController::handleRoundFinished()
{
    finishedRounds += 1;
    bossHpPercent = qMax(0, bossHpPercent - 20);
    if (hud) {
        hud->setBossHP(bossHpPercent);
    }

    if (finishedRounds >= 5) {
        if (hud) {
            hud->stopCountdown();
        }
        QMessageBox::information(nullptr, "胜利", "Boss 已被击败！恭喜通关！");
        emit battleWon();
        if (jigsaw) jigsaw->close();
        if (hud) hud->close();
        return;
    }

    startOneRound();
}


