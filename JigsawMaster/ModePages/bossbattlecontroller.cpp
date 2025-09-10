#include "bossbattlecontroller.h"
#include "bossbattlewindow.h"
#include "../JigsawPages/jigsaw33.h"
#include "../JigsawPages/jigsaw44.h"
#include "../JigsawPages/jigsaw33rotate.h"
#include "../JigsawPages/jigsaw55.h"
#include "../JigsawPages/jigsawtriangle.h"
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
    hud->startCountdown(50);

    startOneRound();
}

void BossBattleController::startOneRound()
{
    if (jigsaw) {
        jigsaw->deleteLater();
        jigsaw = nullptr;
    }

    switch (finishedRounds) {
    case 0: {
        Jigsaw33 *w = new Jigsaw33(":/images/challenge/memory1.jpg");
        jigsaw = w;
        QObject::connect(w, &Jigsaw33::sendTime, this, [this](QString){ handleRoundFinished(); });
        break;
    }
    case 1: {
        Jigsaw44 *w = new Jigsaw44(":/images/challenge/memory2.jpg");
        jigsaw = w;
        QObject::connect(w, &Jigsaw44::sendTime, this, [this](QString){ handleRoundFinished(); });
        break;
    }
    case 2: {
        Jigsaw33Rotate *w = new Jigsaw33Rotate(":/images/challenge/memory3.jpg");
        jigsaw = w;
        QObject::connect(w, &Jigsaw33Rotate::sendTime, this, [this](QString){ handleRoundFinished(); });
        break;
    }
    case 3: {
        Jigsaw55 *w = new Jigsaw55(":/images/challenge/memory4.jpg");
        jigsaw = w;
        QObject::connect(w, &Jigsaw55::sendTime, this, [this](QString){ handleRoundFinished(); });
        break;
    }
    case 4: {
        JigsawTriangle *w = new JigsawTriangle(":/images/challenge/memory5.png");
        jigsaw = w;
        QObject::connect(w, &JigsawTriangle::sendTime, this, [this](QString){ handleRoundFinished(); });
        break;
    }
    default:
        break;
    }

    if (jigsaw) {
        jigsaw->setAttribute(Qt::WA_DeleteOnClose);
        QObject::connect(jigsaw, &QObject::destroyed, this, [this](){
            // 窗口关闭时，如果未因胜利或失败而关闭，不处理
        });
        jigsaw->show();
    }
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
        QMessageBox::information(nullptr, "胜利", "恭喜你，击败了BIT的恶龙，拯救了大家的记忆!");
        QMessageBox::information(nullptr, "胜利", "你是BIT的拼图英雄！");
        emit battleWon();
        if (jigsaw) jigsaw->close();
        if (hud) hud->close();
        return;
    }

    // 每轮完成增加40秒，封顶80秒
    if (hud) {
        hud->addBonusSeconds(40);
    }

    startOneRound();
}


