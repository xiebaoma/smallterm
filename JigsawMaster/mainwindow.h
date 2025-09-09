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
#include <QLabel>
#include <QMessageBox>
#include <QStackedWidget>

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

<<<<<<< HEAD
=======

>>>>>>> localdatabase
private slots:

    void onStartGameClicked();
    void onPKModeClicked();
    void onRecordClicked();
    void onExitButtonClicked();
    void onCustomPuzzleButtonClicked();
    void onBackToMainPage();
    void onFreeModeRequested();

private:
    void setupUI();
    void setupMainPage();
    void setupConnections();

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

    // 拼图自定义页面
    PuzzleCustomizationWidget *puzzleCustomizationWidget;
    GameModeWidget *gameModeWidget;
    FreeModeWidget *freeModeWidget;
    PKModeWidget *pkModeWidget;
    RecordWidget *recordWidget;
};

#endif // MAINWINDOW_H

