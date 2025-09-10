#include "bossbattlewindow.h"
#include <QStyle>

BossBattleWindow::BossBattleWindow(QWidget *parent)
    : QWidget(parent)
    , playerHpBar(nullptr)
    , bossHpBar(nullptr)
    , playerLabel(nullptr)
    , bossLabel(nullptr)
    , timer(new QTimer(this))
    , maxCapSeconds(80)
    , remainingSeconds(50)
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
    maxCapSeconds = 80; // 满血上限
    remainingSeconds = qBound(0, seconds, maxCapSeconds);
    int percent = maxCapSeconds > 0 ? static_cast<int>((remainingSeconds * 100.0) / maxCapSeconds) : 0;
    playerHpBar->setValue(percent);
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

void BossBattleWindow::addBonusSeconds(int addSeconds)
{
    if (addSeconds <= 0) return;
    remainingSeconds = qMin(maxCapSeconds, remainingSeconds + addSeconds);
    int percent = maxCapSeconds > 0 ? static_cast<int>((remainingSeconds * 100.0) / maxCapSeconds) : 0;
    playerHpBar->setValue(percent);
}

void BossBattleWindow::onTick()
{
    remainingSeconds = qMax(0, remainingSeconds - 1);
    int percent = maxCapSeconds > 0 ? static_cast<int>((remainingSeconds * 100.0) / maxCapSeconds) : 0;
    playerHpBar->setValue(percent);
    if (remainingSeconds <= 0) {
        timer->stop();
        emit playerHPZero();
    }
}


