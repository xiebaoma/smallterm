#ifndef JIGSAW33_H
#define JIGSAW33_H
#include "jigsawpiecewidget.h"
#include <QMainWindow>
#include <QFileDialog>
#include <QMessageBox>
#include <QDir>
#include <QLabel>
#include <QGridLayout>
#include <QDebug>
#include <QRegularExpression>
#include <QTime>
#include <QTimer>
#include <QKeyEvent>
namespace Ui {
class Jigsaw33;
}

class Jigsaw33 : public QMainWindow
{
    Q_OBJECT

public:
    explicit Jigsaw33(QString photoAddress,QWidget *parent = nullptr);
    ~Jigsaw33();

signals:
    //发送游戏用时
    void sendTime(QString);
private slots:
    void on_uploadButton_clicked();
    void updateTimer();     // 更新计时器显示

protected:
    void keyPressEvent(QKeyEvent *event) override; // 重写键盘事件处理

private:
    QString photoAddress;
    Ui::Jigsaw33 *ui;
    QImage originalImage;
    QImage processedImage;
    QVector<QImage> imagePieces;
    QVector<JigsawPieceWidget*> pieces;
    QVector<QLabel*> targetLabels;
    void setupTargetLabels(); // 初始化目标Label
    void connectPiecesToTargets(); // 连接拼图块和目标Label
    void searchAnswer();
    void endGame();
    bool loadImage(const QString &fileName);
    void processImage();
    void splitImage();
    void savePieces();
    void displayPieces();
    //计时器有关
    QTime *qtime;
    QTimer *timer;          // 计时器
    QTime elapsedTime;      // 经过的时间
    bool isTimerRunning;    // 计时器运行状态

    //接收游戏用时
    void receiveTime(QString);
};

#endif // JIGSAW33_H
