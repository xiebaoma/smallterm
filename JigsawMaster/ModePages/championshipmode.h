#ifndef CHAMPIONSHIPMODE_H
#define CHAMPIONSHIPMODE_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QVector>
#include "../JigsawPages/jigsaw33.h"
#include "../JigsawPages/jigsaw44.h"
#include "../JigsawPages/jigsaw55.h"
#include "../JigsawPages/jigsawtriangle.h"
#include "../JigsawPages/jigsaw33rotate.h"
#include "../cloudrankingservice.h"

namespace Ui {
class championshipMode;
}

class championshipMode : public QMainWindow
{
    Q_OBJECT

public:
    explicit championshipMode(QWidget *parent = nullptr);
    ~championshipMode();
    static bool isOpen();

private slots:
    void startGame3x3();
    void startGame4x4();
    void startGame5x5();
    void startGameTriangle();
    void startGame3x3Rotate();
    void openNextJigsaw33();
    void openNextJigsaw44();
    void openNextJigsaw55();
    void openNextJigsawTriangle();
    void openNextJigsaw33Rotate();

private:
    void startGame(); // Added declaration of startGame
    Ui::championshipMode *ui;
    static bool s_isOpen;
    QString difficulty;
    bool gameRunning = false; // 比赛进行标志，防止重复开启
    bool copyImagesToCache(const QStringList& imagePaths);
    QStringList images;
    int totaltime=0;
    int jigsawCounter = 0;
    QVector<QString> imagePaths = {
        "championshipCache/1.jpg",
        "championshipCache/2.jpg",
        "championshipCache/3.jpg"
    };
    QVector<int> puzzleTimes = {0, 0, 0};
    QSqlDatabase db;
    bool initDatabase();
    bool saveRecord();
    bool isGameCompleted = false;  // 标记游戏是否正常完成
    void onJigsaw33Completed();    // 处理拼图完成
    void onJigsaw33Closed();       // 处理拼图窗口关闭
    void onJigsaw44Completed();    // 处理4x4拼图完成
    void onJigsaw44Closed();       // 处理4x4拼图窗口关闭
    void onJigsaw55Completed();    // 处理5x5拼图完成
    void onJigsaw55Closed();       // 处理5x5拼图窗口关闭
    void onJigsawTriangleCompleted(); // 处理三角形拼图完成
    void onJigsawTriangleClosed();    // 处理三角形拼图窗口关闭
    void onJigsaw33RotateCompleted(); // 处理3x3旋转拼图完成
    void onJigsaw33RotateClosed();    // 处理3x3旋转拼图窗口关闭
    void showGameCompletedDialog(); // 显示游戏完成对话框
    void showGameInterruptedDialog(); // 显示游戏中断对话框
    void setControlsEnabled(bool enabled); // 启用/禁用按钮
    void promptUploadToCloud(); // 提示上传到云端
    CloudRankingService *cloudService; // 云端排名服务
};

#endif // CHAMPIONSHIPMODE_H
