#ifndef CHAMPIONSHIPMODE_H
#define CHAMPIONSHIPMODE_H

#include <QMainWindow>
#include "../JigsawPages/jigsaw33.h"
#include "../JigsawPages/jigsaw44.h"
namespace Ui {
class championshipMode;
}

class championshipMode : public QMainWindow
{
    Q_OBJECT

public:
    explicit championshipMode(QWidget *parent = nullptr);
    ~championshipMode();

private:
    Ui::championshipMode *ui;
    QString difficulty;
    void startGame();
    bool copyImagesToCache(const QStringList& imagePaths);
    QStringList images;
    int totaltime=0;
    int jigsawCounter = 0;
    QVector<QString> imagePaths = {
        "championshipCache/1.jpg",
        "championshipCache/2.jpg",
        "championshipCache/3.jpg"
    };
    void openNextJigsaw33();
};

#endif // CHAMPIONSHIPMODE_H
