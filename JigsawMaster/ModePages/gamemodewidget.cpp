#include "gamemodewidget.h"
#include <QFontDatabase>
#include <QMessageBox>
#include "../challengemode.h"
#include "championshipMode.h"
GameModeWidget::GameModeWidget(QWidget *parent)
    : QWidget(parent)
    , mainLayout(nullptr)
    , titleLabel(nullptr)
    , freeModeButton(nullptr)
    , challengeModeButton(nullptr)
    , backButton(nullptr)
{
    setupUI();
    setupConnections();
}

GameModeWidget::~GameModeWidget()
{
}

void GameModeWidget::setupUI()
{
    mainLayout = new QVBoxLayout(this);


    // Set up title with decorative font
    QString fontFamily = "Monotype Corsiva";
    QFontDatabase database;
    int fontId = QFontDatabase().addApplicationFont("://fonts/fonts/GreatVibes-Regular.ttf");
    if (fontId != -1) {
        fontFamily = QFontDatabase().applicationFontFamilies(fontId).at(0);
    } else if (!database.families().contains("Monotype Corsiva")) {
        fontFamily = "Segoe Script";
        QMessageBox::warning(this, "Font Warning", "Great Vibes and Monotype Corsiva not found, using Segoe Script");
    }

    titleLabel = new QLabel("选择游戏模式", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("QLabel { "
                              "font-family: '" + fontFamily + "'; "
                                             "font-size: 48px; font-weight: bold; "
                                             "color: #ecf0f1; "
                                             "background: qlineargradient(x1:0, y1:0, x2:1, y2:1, "
                                             "stop:0 #3498db, stop:0.5 #2980b9, stop:1 #2c3e50); "
                                             "border-radius: 15px; padding: 15px; "
                                             "border: 2px solid #1abc9c; }");

    freeModeButton = new QPushButton("自由模式", this);
    freeModeButton->setMinimumSize(200, 50);
    freeModeButton->setStyleSheet("QPushButton { "
                                  "font-size: 20px; background-color: #1abc9c; color: white; "
                                  "border: none; border-radius: 10px; padding: 10px 20px; "
                                  "font-weight: bold; } "
                                  "QPushButton:hover { background-color: #16a085; } "
                                  "QPushButton:pressed { background-color: #149174; }");

    challengeModeButton = new QPushButton("闯关模式", this);
    challengeModeButton->setMinimumSize(200, 50);
    challengeModeButton->setStyleSheet("QPushButton { "
                                       "font-size: 20px; background-color: #3498db; color: white; "
                                       "border: none; border-radius: 10px; padding: 10px 20px; "
                                       "font-weight: bold; } "
                                       "QPushButton:hover { background-color: #2980b9; } "
                                       "QPushButton:pressed { background-color: #2471a3; }");
    championshipModeButton = new QPushButton("比赛模式", this);
    championshipModeButton->setMinimumSize(200, 50);
    championshipModeButton->setStyleSheet("QPushButton { "
                                       "font-size: 20px; background-color: #4dabf7; color: white; "
                                       "border: none; border-radius: 10px; padding: 10px 20px; "
                                       "font-weight: bold; } "
                                       "QPushButton:hover { background-color: #339af0; } "
                                       "QPushButton:pressed { background-color: #228be6; }");
    backButton = new QPushButton("返回", this);
    backButton->setMinimumSize(200, 50);
    backButton->setStyleSheet("QPushButton { "
                              "font-size: 20px; background-color: #e74c3c; color: white; "
                              "border: none; border-radius: 10px; padding: 10px 20px; "
                              "font-weight: bold; } "
                              "QPushButton:hover { background-color: #c0392b; } "
                              "QPushButton:pressed { background-color: #a93226; }");

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    QVBoxLayout *buttonVerticalLayout = new QVBoxLayout();
    buttonVerticalLayout->addWidget(freeModeButton);
    buttonVerticalLayout->addSpacing(20);
    buttonVerticalLayout->addWidget(challengeModeButton);
    buttonVerticalLayout->addSpacing(20);
    buttonVerticalLayout->addWidget(championshipModeButton);
    buttonVerticalLayout->addSpacing(20);
    buttonVerticalLayout->addWidget(backButton);
    buttonLayout->addLayout(buttonVerticalLayout);
    buttonLayout->addStretch();

    mainLayout->addStretch();
    mainLayout->addWidget(titleLabel);
    mainLayout->addSpacing(50);
    mainLayout->addLayout(buttonLayout);
    mainLayout->addStretch();

    setLayout(mainLayout);
}

void GameModeWidget::setupConnections()
{
    connect(freeModeButton, &QPushButton::clicked, this, &GameModeWidget::onFreeModeClicked);
    connect(challengeModeButton, &QPushButton::clicked, this, &GameModeWidget::onChallengeModeClicked);
    connect(backButton, &QPushButton::clicked, this, &GameModeWidget::onBackClicked);
    connect(championshipModeButton, &QPushButton::clicked, this, &GameModeWidget::onChampionshipModeClicked);
}

void GameModeWidget::onFreeModeClicked()
{
    emit freeModeRequested();
}

void GameModeWidget::onChallengeModeClicked()
{
    //QMessageBox::information(this, "提示", "闯关模式功能将在后续版本中实现！");
    // Future: emit challengeModeRequested();
    ChallengeMode* challenge =new ChallengeMode();
    challenge->setAttribute(Qt::WA_DeleteOnClose);
    challenge->show();
}

void GameModeWidget::onChampionshipModeClicked(){
    championshipModeButton->setEnabled(false);
    if (championshipMode::isOpen()) {
        QMessageBox::information(this, "提示", "已有比赛模式在进行中，请先结束当前比赛。");
        championshipModeButton->setEnabled(true);
        return;
    }
    championshipMode* championship = new championshipMode();
    championship->setAttribute(Qt::WA_DeleteOnClose);
    championship->show();
    // 监听窗口销毁，恢复按钮
    connect(championship, &QObject::destroyed, this, [this](){
        championshipModeButton->setEnabled(true);
    });
}

void GameModeWidget::onBackClicked()
{
    emit backToMainRequested();
}
