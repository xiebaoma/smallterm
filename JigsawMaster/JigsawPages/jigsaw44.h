#ifndef JIGSAW44_H
#define JIGSAW44_H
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
class Jigsaw44;
}

class Jigsaw44 : public QMainWindow
{
    Q_OBJECT

public:
    explicit Jigsaw44(QString photoAddress,QWidget *parent = nullptr);
    ~Jigsaw44();

signals:
    void sendTime(QString);
private slots:
    void on_uploadButton_clicked();
    void updateTimer();     // 更新计时器显示

protected:
    void keyPressEvent(QKeyEvent *event) override; // 重写键盘事件处理

private:
    QString photoAddress;
    Ui::Jigsaw44 *ui;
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
    //接受游戏用时
    void receiveTime(QString);
    //计时器有关
    QTime *qtime;
    QTimer *timer;          // 计时器
    QTime elapsedTime;      // 经过的时间
    bool isTimerRunning;    // 计时器运行状态

};

#endif // JIGSAW44_H
