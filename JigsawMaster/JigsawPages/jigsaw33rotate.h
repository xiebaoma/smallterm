#ifndef JIGSAW33ROTATE_H
#define JIGSAW33ROTATE_H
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
class Jigsaw33Rotate;
}

// 旋转方向枚举
enum class RotationDirection {
    Normal = 0,     // 0度 - 正常方向
    Rotate90 = 1,   // 90度 - 顺时针旋转90度
    Rotate180 = 2,  // 180度 - 顺时针旋转180度
    Rotate270 = 3   // 270度 - 顺时针旋转270度
};

class Jigsaw33Rotate : public QMainWindow
{
    Q_OBJECT

public:
    explicit Jigsaw33Rotate(QString photoAddress, QWidget *parent = nullptr);
    ~Jigsaw33Rotate();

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
    Ui::Jigsaw33Rotate *ui;
    QImage originalImage;
    QImage processedImage;
    QVector<QImage> imagePieces;
    QVector<JigsawPieceWidget*> pieces;
    QVector<QLabel*> targetLabels;
    
    // 旋转相关成员变量
    QVector<RotationDirection> pieceRotations;  // 每个拼图块的旋转方向
    JigsawPieceWidget* currentDraggingPiece;    // 当前正在拖拽的拼图块
    
    void setupTargetLabels(); // 初始化目标Label
    void connectPiecesToTargets(); // 连接拼图块和目标Label
    void searchAnswer();
    void endGame();
    bool loadImage(const QString &fileName);
    void processImage();
    void splitImage();
    void savePieces();
    void displayPieces();
    
    // 旋转相关方法
    void rotateCurrentPiece(); // 旋转当前拖拽的拼图块
    void applyRotationToPiece(JigsawPieceWidget* piece, RotationDirection direction); // 应用旋转到指定拼图块
    QImage rotateImage(const QImage& image, RotationDirection direction); // 旋转图片
    RotationDirection getRandomRotation(); // 获取随机旋转方向
    bool isCorrectRotation(JigsawPieceWidget* piece, QLabel* target); // 检查拼图块在目标位置的旋转是否正确
    
    //计时器有关
    QTime *qtime;
    QTimer *timer;          // 计时器
    QTime elapsedTime;      // 经过的时间
    bool isTimerRunning;    // 计时器运行状态

    //接收游戏用时
    void receiveTime(QString);
};

#endif // JIGSAW33ROTATE_H
