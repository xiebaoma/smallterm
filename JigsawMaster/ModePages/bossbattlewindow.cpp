#include "bossbattlewindow.h"
#include <QStyle>

BossBattleWindow::BossBattleWindow(QWidget *parent)
    : QWidget(parent)
    , playerHpBar(nullptr)
    , bossHpBar(nullptr)
    , playerLabel(nullptr)
    , bossLabel(nullptr)
    , timer(new QTimer(this))
    , totalSeconds(250)
    , elapsedSeconds(0)
{
    setWindowTitle("Boss 战 - 血量界面");
    setFixedSize(360, 160);

    QVBoxLayout *root = new QVBoxLayout(this);
    QHBoxLayout *playerRow = new QHBoxLayout();
    QHBoxLayout *bossRow = new QHBoxLayout();

    playerLabel = new QLabel("玩家 HP", this);
    bossLabel = new QLabel("Boss HP", this);

    playerHpBar = new QProgressBar(this);
    bossHpBar = new QProgressBar(this);
    playerHpBar->setRange(0, 100);
    bossHpBar->setRange(0, 100);
    playerHpBar->setValue(100);
    bossHpBar->setValue(100);

    playerRow->addWidget(playerLabel);
    playerRow->addWidget(playerHpBar);
    bossRow->addWidget(bossLabel);
    bossRow->addWidget(bossHpBar);

    root->addLayout(playerRow);
    root->addLayout(bossRow);
    setLayout(root);

    connect(timer, &QTimer::timeout, this, &BossBattleWindow::onTick);
}

BossBattleWindow::~BossBattleWindow() {}

void BossBattleWindow::startCountdown(int seconds)
{
    totalSeconds = seconds;
    elapsedSeconds = 0;
    playerHpBar->setValue(100);
    timer->start(1000);
}

void BossBattleWindow::stopCountdown()
{
    timer->stop();
}

void BossBattleWindow::setBossHP(int percent)
{
    bossHpBar->setValue(qBound(0, percent, 100));
}

void BossBattleWindow::onTick()
{
    elapsedSeconds += 1;
    int remaining = qMax(0, totalSeconds - elapsedSeconds);
    int percent = totalSeconds > 0 ? static_cast<int>((remaining * 100.0) / totalSeconds) : 0;
    playerHpBar->setValue(percent);
    if (remaining <= 0) {
        timer->stop();
        emit playerHPZero();
    }
}


