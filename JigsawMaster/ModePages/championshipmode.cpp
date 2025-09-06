#include "championshipmode.h"
#include "ui_championshipmode.h"
#include <QPushButton>
#include <algorithm>
#include <random>
#include <QDir>
#include <QDebug>

championshipMode::championshipMode(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::championshipMode)
{
    jigsawCounter=0;
    ui->setupUi(this);
    connect(ui->startButton,&QPushButton::clicked,this,&championshipMode::startGame);
    images={
        ":/source/images/championship/image (1).jpg",
        ":/source/images/championship/image (2).jpg",
        ":/source/images/championship/image (3).jpg",
        ":/source/images/championship/image (4).jpg",
        ":/source/images/championship/image (5).jpg",
        ":/source/images/championship/image (6).jpg",
        ":/source/images/championship/image (7).jpg",
        ":/source/images/championship/image (8).jpg",
        ":/source/images/championship/image (9).jpg",
        ":/source/images/championship/image (10).jpg",
        ":/source/images/championship/image (11).jpg",
        ":/source/images/championship/image (12).jpg",
        ":/source/images/championship/image (13).jpg",
        ":/source/images/championship/image (14).jpg",
        ":/source/images/championship/image (15).jpg",
        ":/source/images/championship/image (16).jpg",
        ":/source/images/championship/image (17).jpg",
        ":/source/images/championship/image (18).jpg",
        ":/source/images/championship/image (19).jpg",
        ":/source/images/championship/image (20).jpg"
    };
}

championshipMode::~championshipMode()
{
    delete ui;
}

void championshipMode::startGame(){
    difficulty=ui->chooseDifficulty->currentText();

    //随机取三个图片
    std::random_device rd;
    std::mt19937 g(rd());
    QStringList shuffled = images;
    std::shuffle(shuffled.begin(), shuffled.end(), g);
    QStringList selectedImages = shuffled.mid(0, 3);
    if(!copyImagesToCache(selectedImages)){
        qDebug() << "启动失败";
    }
    //开始游戏！
    if(difficulty=="3x3"){
        openNextJigsaw33();
    }
    else{
        QMessageBox::information(this, "还未开发", "前面的区域，以后再来探索吧！");
    }
}

//jigsaw33的开启窗口
void championshipMode::openNextJigsaw33() {
    if (jigsawCounter >= imagePaths.size()) {
        QMessageBox::information(this, "恭喜",
                                 QString("比赛模式拼图完成！\n用时: %1秒").arg(totaltime));
        return;
    }

    QString imagePath = imagePaths[jigsawCounter];
    jigsawCounter++;

    Jigsaw33 *jigsaw33 = new Jigsaw33(imagePath);
    jigsaw33->setAttribute(Qt::WA_DeleteOnClose);
    //连接窗口关闭信号到槽函数，以便打开下一个窗口
    connect(jigsaw33, &Jigsaw33::destroyed, this, [this]() {
        QTimer::singleShot(0, this, [this]() {
            openNextJigsaw33();
        });
    });
    //接收时间并计算总用时
    connect(jigsaw33,&Jigsaw33::sendTime,[&](QString time){
        QStringList parts = time.split(':');
        int minutes = parts[0].toInt();
        int seconds = parts[1].toInt();
        totaltime+=minutes*60+seconds;
        qDebug() << "totaltime:" << totaltime;
    });
    jigsaw33->show();
}

//提取图片到缓存
bool championshipMode::copyImagesToCache(const QStringList& imagePaths) {
    // 创建缓存目录
    QDir cacheDir("championshipCache");
    if (!cacheDir.exists()) {
        if (!cacheDir.mkpath(".")) {
            qWarning() << "Failed to create cache directory";
            return false;
        }
        qDebug() << "Created cache directory:" << cacheDir.absolutePath();
    }

    bool allSuccess = true;
    int counter = 1;  // 添加计数器

    // 复制每个图片文件
    for (const QString& qrcPath : imagePaths) {
        // 从原文件获取扩展名
        QFileInfo fileInfo(qrcPath);
        QString extension = fileInfo.suffix();  // 获取文件扩展名，如 "jpg"

        // 按顺序生成文件名：1.jpg, 2.jpg, 3.jpg...
        QString fileName = QString::number(counter) + "." + extension;
        QString destPath = cacheDir.filePath(fileName);

        // 加载qrc资源中的图片
        QImage image(qrcPath);
        if (image.isNull()) {
            qWarning() << "Failed to load image:" << qrcPath;
            allSuccess = false;
            counter++;  // 即使失败也要递增计数器
            continue;
        }

        // 保存到缓存目录
        if (!image.save(destPath)) {
            qWarning() << "Failed to save image:" << destPath;
            allSuccess = false;
        } else {
            qDebug() << "Saved image:" << destPath;
        }

        counter++;  // 递增计数器
    }

    return allSuccess;
}
