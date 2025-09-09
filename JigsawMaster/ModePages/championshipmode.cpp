<<<<<<< HEAD
=======
// championshipmode.cpp
>>>>>>> localdatabase
#include "championshipmode.h"
#include "ui_championshipmode.h"
#include <QPushButton>
#include <algorithm>
#include <random>
#include <QDir>
#include <QDebug>
<<<<<<< HEAD
=======
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDateTime>
#include <QTimer>
>>>>>>> localdatabase

championshipMode::championshipMode(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::championshipMode)
{
<<<<<<< HEAD
    jigsawCounter=0;
    ui->setupUi(this);
    connect(ui->startButton,&QPushButton::clicked,this,&championshipMode::startGame);
    images={
=======
    jigsawCounter = 0;
    ui->setupUi(this);
    connect(ui->startButton, &QPushButton::clicked, this, &championshipMode::startGame);
    images = {
>>>>>>> localdatabase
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
<<<<<<< HEAD
        ":/source/images/championship/image (19).jpg",
        ":/source/images/championship/image (20).jpg"
    };
=======
        ":/source/images/championship/image (19).jpg"
    };

    if (!initDatabase()) {
        QMessageBox::critical(this, "数据库错误", "无法初始化数据库！");
    }
>>>>>>> localdatabase
}

championshipMode::~championshipMode()
{
<<<<<<< HEAD
    delete ui;
}

void championshipMode::startGame(){
    difficulty=ui->chooseDifficulty->currentText();

    //随机取三个图片
=======
    db.close();
    QSqlDatabase::removeDatabase("champ_connection"); // 清理连接
    delete ui;
}

bool championshipMode::initDatabase()
{
    qDebug() << "Current working directory:" << QDir::currentPath();
    qDebug() << "Available drivers:" << QSqlDatabase::drivers();
    qDebug() << "Plugin paths:" << QCoreApplication::libraryPaths();

    db = QSqlDatabase::addDatabase("QSQLITE", "champ_connection");
    db.setDatabaseName(QDir::currentPath() + "/championship.db");
    qDebug() << "Attempting to open database at:" << db.databaseName();

    if (!db.open()) {
        qDebug() << "Database open error:" << db.lastError().text();
        return false;
    }

    QSqlQuery query(db); // 确保查询使用正确的数据库对象
    QString createTableQuery = R"(
        CREATE TABLE IF NOT EXISTS championship_mode (
            user_id INTEGER PRIMARY KEY AUTOINCREMENT,
            difficulty TEXT NOT NULL,
            first_time INTEGER NOT NULL,
            second_time INTEGER NOT NULL,
            third_time INTEGER NOT NULL,
            total_time INTEGER NOT NULL,
            timestamp TEXT NOT NULL
        )
    )";

    if (!query.exec(createTableQuery)) {
        qDebug() << "Create table error:" << query.lastError().text();
        return false;
    }

    qDebug() << "Database initialized successfully";
    return true;
}

bool championshipMode::saveRecord()
{
    QSqlQuery query(db); // 使用 db 对象
    query.prepare(R"(
        INSERT INTO championship_mode (difficulty, first_time, second_time, third_time, total_time, timestamp)
        VALUES (:difficulty, :first_time, :second_time, :third_time, :total_time, :timestamp)
    )");
    query.bindValue(":difficulty", difficulty);
    query.bindValue(":first_time", puzzleTimes[0]);
    query.bindValue(":second_time", puzzleTimes[1]);
    query.bindValue(":third_time", puzzleTimes[2]);
    query.bindValue(":total_time", totaltime);
    query.bindValue(":timestamp", QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));

    if (!query.exec()) {
        qDebug() << "Insert error:" << query.lastError().text();
        return false;
    }
    return true;
}

void championshipMode::startGame()
{
    difficulty = ui->chooseDifficulty->currentText();
    totaltime = 0;
    puzzleTimes.fill(0);
    jigsawCounter = 0;

    // 随机取三个图片
>>>>>>> localdatabase
    std::random_device rd;
    std::mt19937 g(rd());
    QStringList shuffled = images;
    std::shuffle(shuffled.begin(), shuffled.end(), g);
    QStringList selectedImages = shuffled.mid(0, 3);
<<<<<<< HEAD
    if(!copyImagesToCache(selectedImages)){
        qDebug() << "启动失败";
    }
    //开始游戏！
    if(difficulty=="3x3"){
        openNextJigsaw33();
    }
    else{
=======

    if (!copyImagesToCache(selectedImages)) {
        qDebug() << "启动失败";
        return;
    }

    // 开始游戏！
    if (difficulty == "3x3") {
        openNextJigsaw33();
    } else {
>>>>>>> localdatabase
        QMessageBox::information(this, "还未开发", "前面的区域，以后再来探索吧！");
    }
}

<<<<<<< HEAD
//jigsaw33的开启窗口
void championshipMode::openNextJigsaw33() {
    if (jigsawCounter >= imagePaths.size()) {
=======
void championshipMode::openNextJigsaw33()
{
    if (jigsawCounter >= imagePaths.size()) {
        // 保存记录
        if (saveRecord()) {
            qDebug() << "记录保存成功";
        } else {
            qDebug() << "记录保存失败";
        }

>>>>>>> localdatabase
        QMessageBox::information(this, "恭喜",
                                 QString("比赛模式拼图完成！\n用时: %1秒").arg(totaltime));
        return;
    }

<<<<<<< HEAD
    QString imagePath = imagePaths[jigsawCounter];
=======
    int currentIndex = jigsawCounter; // 捕获当前索引
    QString imagePath = imagePaths[currentIndex];
>>>>>>> localdatabase
    jigsawCounter++;

    Jigsaw33 *jigsaw33 = new Jigsaw33(imagePath);
    jigsaw33->setAttribute(Qt::WA_DeleteOnClose);
<<<<<<< HEAD
    //连接窗口关闭信号到槽函数，以便打开下一个窗口
=======

    // 连接关闭信号
>>>>>>> localdatabase
    connect(jigsaw33, &Jigsaw33::destroyed, this, [this]() {
        QTimer::singleShot(0, this, [this]() {
            openNextJigsaw33();
        });
    });
<<<<<<< HEAD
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
=======

    // 接收时间
    connect(jigsaw33, &Jigsaw33::sendTime, [this, currentIndex](QString time) {
        QStringList parts = time.split(':');
        int minutes = parts[0].toInt();
        int seconds = parts[1].toInt();
        int puzzleTime = minutes * 60 + seconds;
        puzzleTimes[currentIndex] = puzzleTime;
        totaltime += puzzleTime;
        qDebug() << "Puzzle " << currentIndex + 1 << " time:" << puzzleTime;
        qDebug() << "Total time:" << totaltime;
    });

    jigsaw33->show();
}

bool championshipMode::copyImagesToCache(const QStringList& selectedImages)
{
>>>>>>> localdatabase
    QDir cacheDir("championshipCache");
    if (!cacheDir.exists()) {
        if (!cacheDir.mkpath(".")) {
            qWarning() << "Failed to create cache directory";
            return false;
        }
        qDebug() << "Created cache directory:" << cacheDir.absolutePath();
    }

    bool allSuccess = true;
<<<<<<< HEAD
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
=======
    int counter = 1;

    for (const QString& qrcPath : selectedImages) {
        QFileInfo fileInfo(qrcPath);
        QString extension = fileInfo.suffix();
        QString fileName = QString::number(counter) + "." + extension;
        QString destPath = cacheDir.filePath(fileName);

>>>>>>> localdatabase
        QImage image(qrcPath);
        if (image.isNull()) {
            qWarning() << "Failed to load image:" << qrcPath;
            allSuccess = false;
<<<<<<< HEAD
            counter++;  // 即使失败也要递增计数器
            continue;
        }

        // 保存到缓存目录
=======
            counter++;
            continue;
        }

>>>>>>> localdatabase
        if (!image.save(destPath)) {
            qWarning() << "Failed to save image:" << destPath;
            allSuccess = false;
        } else {
            qDebug() << "Saved image:" << destPath;
        }

<<<<<<< HEAD
        counter++;  // 递增计数器
=======
        counter++;
>>>>>>> localdatabase
    }

    return allSuccess;
}
