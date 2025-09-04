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
namespace Ui {
class Jigsaw33;
}

class Jigsaw33 : public QMainWindow
{
    Q_OBJECT

public:
    explicit Jigsaw33(QString photoAddress,QWidget *parent = nullptr);
    ~Jigsaw33();

private slots:
    void on_uploadButton_clicked();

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


    bool loadImage(const QString &fileName);
    void processImage();
    void splitImage();
    void savePieces();
    void displayPieces();
};

#endif // JIGSAW33_H
