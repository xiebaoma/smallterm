#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "./ModePages/puzzlecustomizationwidget.h"
#include "./ModePages/freemodewidget.h"
#include "./ModePages/pkmodewidget.h"
#include "./ModePages/recordwidget.h"
#include "./ModePages/gamemodewidget.h"

#include <QMainWindow>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QMessageBox>
#include <QStackedWidget>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QSoundEffect>
#include <QToolButton>

// 前向声明
class PuzzleCustomizationWidget;
class GameModeWidget;
class FreeModeWidget;
class PKModeWidget;
class RecordWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private slots:

    void onStartGameClicked();
    void onPKModeClicked();
    void onRecordClicked();
    void onExitButtonClicked();
    void onCustomPuzzleButtonClicked();
    void onBackToMainPage();
    void onFreeModeRequested();
    //bgm
    void importLocalAudio();
    void playClickSound();
    void onBgmToggleClicked();

private:
    void setupUI();
    void setupMainPage();
    void setupConnections();
    bool eventFilter(QObject *obj, QEvent *event) override;

    // 主要组件
    QStackedWidget *stackedWidget;

    // 主页面组件
    QWidget *mainPageWidget;
    QLabel *titleLabel;
    QPushButton *startButton;
    QPushButton *PKButton;
    QPushButton *recordButton;
    QPushButton *customPuzzleButton;
    QPushButton *exitButton;
    QPushButton *importButton;

    // 拼图自定义页面
    PuzzleCustomizationWidget *puzzleCustomizationWidget;
    GameModeWidget *gameModeWidget;
    FreeModeWidget *freeModeWidget;
    PKModeWidget *pkModeWidget;
    RecordWidget *recordWidget;

    QMap<QObject*, QRect> originalGeometries; // 存储按钮的原始几何形状

    // bgm
    QMediaPlayer *backgroundPlayer;
    QAudioOutput *audioOutput;
    // 按钮点击音效
    QSoundEffect* clickSoundEffect;
    bool soundLoaded;
    //bgm开关
    QToolButton *bgmToggleButton;
    bool bgmMuted;
};

#endif // MAINWINDOW_H

