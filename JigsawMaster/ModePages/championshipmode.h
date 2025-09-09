// championshipmode.h
#ifndef CHAMPIONSHIPMODE_H
#define CHAMPIONSHIPMODE_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QVector>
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

private slots:
    void startGame();
    void openNextJigsaw33();

private:
    Ui::championshipMode *ui;
    QString difficulty;
    QStringList images;
    QVector<QString> imagePaths = {
        "championshipCache/1.jpg",
        "championshipCache/2.jpg",
        "championshipCache/3.jpg"
    };
    int jigsawCounter = 0;
    int totaltime = 0;
    QVector<int> puzzleTimes = {0, 0, 0};
    QSqlDatabase db;
    bool initDatabase();
    bool saveRecord();
    bool copyImagesToCache(const QStringList& selectedImages);
};

#endif // CHAMPIONSHIPMODE_H
