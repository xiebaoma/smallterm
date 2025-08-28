#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QStackedWidget>

// 前向声明
class PuzzleCustomizationWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onExitButtonClicked();
    void onCustomPuzzleButtonClicked();
    void onBackToMainPage();

private:
    void setupUI();
    void setupMainPage();
    void setupConnections();

    // 主要组件
    QStackedWidget *stackedWidget;

    // 主页面组件
    QWidget *mainPageWidget;
    QLabel *titleLabel;
    QPushButton *customPuzzleButton;
    QPushButton *exitButton;

    // 拼图自定义页面
    PuzzleCustomizationWidget *puzzleCustomizationWidget;
};

#endif // MAINWINDOW_H

