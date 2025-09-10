#include "championshipmode.h"
#include "ui_championshipmode.h"
#include <QPushButton>
#include <algorithm>
#include <random>
#include <QDir>
#include <QDebug>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDateTime>
#include <QTimer>
#include"../databaseManager.h"

bool championshipMode::s_isOpen = false;

bool championshipMode::isOpen(){
    return s_isOpen;
}

championshipMode::championshipMode(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::championshipMode)
{
    s_isOpen = true;
    jigsawCounter = 0;
    ui->setupUi(this);
    connect(ui->startButton, &QPushButton::clicked, this, &championshipMode::startGame);
    images = {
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
        ":/source/images/championship/image (19).jpg"
    };

    if (!initDatabase()) {
        QMessageBox::critical(this, "数据库错误", "无法初始化数据库！");
    }
}

championshipMode::~championshipMode()
{
    s_isOpen = false;
    db.close();
    QSqlDatabase::removeDatabase("champ_connection"); // 清理连接
    delete ui;
}

bool championshipMode::initDatabase()
{
    QString path = QDir::currentPath();
    QDir dirsum(path);
    dirsum.cdUp();
    dirsum.cdUp();
    path = dirsum.path();
    db = QSqlDatabase::addDatabase("QSQLITE", "champ_connection");
    db.setDatabaseName(path + "/localDatabase.db");
    qDebug() << "Attempting to open database at:" << db.databaseName();

    if (!db.open()) {
        qDebug() << "Database open error:" << db.lastError().text();
        return false;
    }

    QSqlQuery query(db); // 确保查询使用正确的数据库对象
    QString createTableQuery = R"(
        CREATE TABLE IF NOT EXISTS championship_mode (
            username INTEGER PRIMARY KEY AUTOINCREMENT,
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
    QString databasename = db.databaseName();
    qDebug()<<databasename;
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
    if (gameRunning) {
        QMessageBox::information(this, "提示", "比赛已开始，请先完成当前比赛。");
        return;
    }
    gameRunning = true;
    setControlsEnabled(false);
    difficulty = ui->chooseDifficulty->currentText();
    totaltime = 0;
    puzzleTimes.fill(0);
    jigsawCounter = 0;
    isGameCompleted = false;  // 重置游戏完成状态
    // 随机取三个图片
    std::random_device rd;
    std::mt19937 g(rd());
    QStringList shuffled = images;
    std::shuffle(shuffled.begin(), shuffled.end(), g);
    QStringList selectedImages = shuffled.mid(0, 3);
    if (!copyImagesToCache(selectedImages)) {
        qDebug() << "启动失败";
        return;
    }

    // 开始游戏！
    if (difficulty == "3x3") {
        openNextJigsaw33();
    } else if (difficulty == "4x4") {
        openNextJigsaw44();
    } else if (difficulty == "5x5") {
        openNextJigsaw55();
    } else if (difficulty == "三角形") {
        openNextJigsawTriangle();
    } else if (difficulty == "3x3旋转") {
        openNextJigsaw33Rotate();
    } else {
        QMessageBox::information(this, "还未开发", "前面的区域，以后再来探索吧！");
        gameRunning = false;
        setControlsEnabled(true);
    }
}
void championshipMode::openNextJigsaw33()
{
    if (jigsawCounter >= imagePaths.size()) {
        // 所有拼图完成
        isGameCompleted = true;
        showGameCompletedDialog();
        gameRunning = false;
        setControlsEnabled(true);
        return;
    }
    // 开启下一局前，重置完成标志
    isGameCompleted = false;
    int currentIndex = jigsawCounter; // 捕获当前索引
    QString imagePath = imagePaths[currentIndex];
    jigsawCounter++;

    Jigsaw33 *jigsaw33 = new Jigsaw33(imagePath);
    jigsaw33->setAttribute(Qt::WA_DeleteOnClose);
    
    // 连接拼图完成信号
    connect(jigsaw33, &Jigsaw33::sendTime, this, [this, currentIndex](QString time) {
        onJigsaw33Completed();
        QStringList parts = time.split(':');
        int minutes = parts[0].toInt();
        int seconds = parts[1].toInt();
        int puzzleTime = minutes * 60 + seconds;
        puzzleTimes[currentIndex] = puzzleTime;
        totaltime += puzzleTime;
        qDebug() << "Puzzle " << currentIndex + 1 << " time:" << puzzleTime;
        qDebug() << "Total time:" << totaltime;
    });
    
    // 连接窗口关闭信号（用于检测人为关闭）
    connect(jigsaw33, &Jigsaw33::destroyed, this, [this]() {
        if (!isGameCompleted) {
            // 如果游戏没有正常完成，说明是人为关闭
            onJigsaw33Closed();
            gameRunning = false;
            setControlsEnabled(true);
        } else {
            // 如果游戏正常完成，继续下一个拼图
            QTimer::singleShot(0, this, [this]() {
                // 进入下一局前，清除上一局完成标志
                isGameCompleted = false;
                openNextJigsaw33();
            });
        }
    });

    jigsaw33->show();
}

void championshipMode::openNextJigsaw44()
{
    if (jigsawCounter >= imagePaths.size()) {
        // 所有拼图完成
        isGameCompleted = true;
        showGameCompletedDialog();
        gameRunning = false;
        setControlsEnabled(true);
        return;
    }
    // 开启下一局前，重置完成标志
    isGameCompleted = false;
    int currentIndex = jigsawCounter; // 捕获当前索引
    QString imagePath = imagePaths[currentIndex];
    jigsawCounter++;

    Jigsaw44 *jigsaw44 = new Jigsaw44(imagePath);
    jigsaw44->setAttribute(Qt::WA_DeleteOnClose);
    
    // 连接拼图完成信号
    connect(jigsaw44, &Jigsaw44::sendTime, this, [this, currentIndex](QString time) {
        onJigsaw44Completed();
        QStringList parts = time.split(':');
        int minutes = parts[0].toInt();
        int seconds = parts[1].toInt();
        int puzzleTime = minutes * 60 + seconds;
        puzzleTimes[currentIndex] = puzzleTime;
        totaltime += puzzleTime;
        qDebug() << "Puzzle " << currentIndex + 1 << " time:" << puzzleTime;
        qDebug() << "Total time:" << totaltime;
    });
    
    // 连接窗口关闭信号（用于检测人为关闭）
    connect(jigsaw44, &Jigsaw44::destroyed, this, [this]() {
        if (!isGameCompleted) {
            // 如果游戏没有正常完成，说明是人为关闭
            onJigsaw44Closed();
            gameRunning = false;
            setControlsEnabled(true);
        } else {
            // 如果游戏正常完成，继续下一个拼图
            QTimer::singleShot(0, this, [this]() {
                isGameCompleted = false;
                openNextJigsaw44();
            });
        }
    });

    jigsaw44->show();
}

void championshipMode::openNextJigsaw55()
{
    if (jigsawCounter >= imagePaths.size()) {
        // 所有拼图完成
        isGameCompleted = true;
        showGameCompletedDialog();
        gameRunning = false;
        setControlsEnabled(true);
        return;
    }
    // 开启下一局前，重置完成标志
    isGameCompleted = false;
    int currentIndex = jigsawCounter; // 捕获当前索引
    QString imagePath = imagePaths[currentIndex];
    jigsawCounter++;

    Jigsaw55 *jigsaw55 = new Jigsaw55(imagePath);
    jigsaw55->setAttribute(Qt::WA_DeleteOnClose);
    
    // 连接拼图完成信号
    connect(jigsaw55, &Jigsaw55::sendTime, this, [this, currentIndex](QString time) {
        onJigsaw55Completed();
        QStringList parts = time.split(':');
        int minutes = parts[0].toInt();
        int seconds = parts[1].toInt();
        int puzzleTime = minutes * 60 + seconds;
        puzzleTimes[currentIndex] = puzzleTime;
        totaltime += puzzleTime;
        qDebug() << "Puzzle " << currentIndex + 1 << " time:" << puzzleTime;
        qDebug() << "Total time:" << totaltime;
    });
    
    // 连接窗口关闭信号（用于检测人为关闭）
    connect(jigsaw55, &Jigsaw55::destroyed, this, [this]() {
        if (!isGameCompleted) {
            // 如果游戏没有正常完成，说明是人为关闭
            onJigsaw55Closed();
            gameRunning = false;
            setControlsEnabled(true);
        } else {
            // 如果游戏正常完成，继续下一个拼图
            QTimer::singleShot(0, this, [this]() {
                isGameCompleted = false;
                openNextJigsaw55();
            });
        }
    });

    jigsaw55->show();
}

void championshipMode::openNextJigsawTriangle()
{
    if (jigsawCounter >= imagePaths.size()) {
        // 所有拼图完成
        isGameCompleted = true;
        showGameCompletedDialog();
        gameRunning = false;
        setControlsEnabled(true);
        return;
    }
    // 开启下一局前，重置完成标志
    isGameCompleted = false;
    int currentIndex = jigsawCounter; // 捕获当前索引
    QString imagePath = imagePaths[currentIndex];
    jigsawCounter++;

    JigsawTriangle *jigsawTriangle = new JigsawTriangle(imagePath);
    jigsawTriangle->setAttribute(Qt::WA_DeleteOnClose);
    
    // 连接拼图完成信号
    connect(jigsawTriangle, &JigsawTriangle::sendTime, this, [this, currentIndex](QString time) {
        onJigsawTriangleCompleted();
        QStringList parts = time.split(':');
        int minutes = parts[0].toInt();
        int seconds = parts[1].toInt();
        int puzzleTime = minutes * 60 + seconds;
        puzzleTimes[currentIndex] = puzzleTime;
        totaltime += puzzleTime;
        qDebug() << "Puzzle " << currentIndex + 1 << " time:" << puzzleTime;
        qDebug() << "Total time:" << totaltime;
    });
    
    // 连接窗口关闭信号（用于检测人为关闭）
    connect(jigsawTriangle, &JigsawTriangle::destroyed, this, [this]() {
        if (!isGameCompleted) {
            // 如果游戏没有正常完成，说明是人为关闭
            onJigsawTriangleClosed();
            gameRunning = false;
            setControlsEnabled(true);
        } else {
            // 如果游戏正常完成，继续下一个拼图
            QTimer::singleShot(0, this, [this]() {
                isGameCompleted = false;
                openNextJigsawTriangle();
            });
        }
    });

    jigsawTriangle->show();
}

void championshipMode::openNextJigsaw33Rotate()
{
    if (jigsawCounter >= imagePaths.size()) {
        // 所有拼图完成
        isGameCompleted = true;
        showGameCompletedDialog();
        gameRunning = false;
        setControlsEnabled(true);
        return;
    }
    // 开启下一局前，重置完成标志
    isGameCompleted = false;
    int currentIndex = jigsawCounter; // 捕获当前索引
    QString imagePath = imagePaths[currentIndex];
    jigsawCounter++;

    Jigsaw33Rotate *jigsaw33Rotate = new Jigsaw33Rotate(imagePath);
    jigsaw33Rotate->setAttribute(Qt::WA_DeleteOnClose);
    
    // 连接拼图完成信号
    connect(jigsaw33Rotate, &Jigsaw33Rotate::sendTime, this, [this, currentIndex](QString time) {
        onJigsaw33RotateCompleted();
        QStringList parts = time.split(':');
        int minutes = parts[0].toInt();
        int seconds = parts[1].toInt();
        int puzzleTime = minutes * 60 + seconds;
        puzzleTimes[currentIndex] = puzzleTime;
        totaltime += puzzleTime;
        qDebug() << "Puzzle " << currentIndex + 1 << " time:" << puzzleTime;
        qDebug() << "Total time:" << totaltime;
    });
    
    // 连接窗口关闭信号（用于检测人为关闭）
    connect(jigsaw33Rotate, &Jigsaw33Rotate::destroyed, this, [this]() {
        if (!isGameCompleted) {
            // 如果游戏没有正常完成，说明是人为关闭
            onJigsaw33RotateClosed();
            gameRunning = false;
            setControlsEnabled(true);
        } else {
            // 如果游戏正常完成，继续下一个拼图
            QTimer::singleShot(0, this, [this]() {
                isGameCompleted = false;
                openNextJigsaw33Rotate();
            });
        }
    });

    jigsaw33Rotate->show();
}

bool championshipMode::copyImagesToCache(const QStringList& selectedImages)
{
    QDir cacheDir("championshipCache");
    if (!cacheDir.exists()) {
        if (!cacheDir.mkpath(".")) {
            qWarning() << "Failed to create cache directory";
            return false;
        }
        qDebug() << "Created cache directory:" << cacheDir.absolutePath();
    }

    bool allSuccess = true;
    int counter = 1;

    for (const QString& qrcPath : selectedImages) {
        QFileInfo fileInfo(qrcPath);
        QString extension = fileInfo.suffix();
        QString fileName = QString::number(counter) + "." + extension;
        QString destPath = cacheDir.filePath(fileName);
        QImage image(qrcPath);
        if (image.isNull()) {
            qWarning() << "Failed to load image:" << qrcPath;
            allSuccess = false;
            counter++;
            continue;
        }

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

void championshipMode::onJigsaw33Completed()
{
    // 标记当前拼图已完成
    isGameCompleted = true;
}

void championshipMode::onJigsaw33Closed()
{
    // 游戏被中断
    showGameInterruptedDialog();
}

void championshipMode::onJigsaw44Completed()
{
    // 标记当前拼图已完成
    isGameCompleted = true;
}

void championshipMode::onJigsaw44Closed()
{
    // 游戏被中断
    showGameInterruptedDialog();
}

void championshipMode::onJigsaw55Completed()
{
    // 标记当前拼图已完成
    isGameCompleted = true;
}

void championshipMode::onJigsaw55Closed()
{
    // 游戏被中断
    showGameInterruptedDialog();
}

void championshipMode::onJigsawTriangleCompleted()
{
    // 标记当前拼图已完成
    isGameCompleted = true;
}

void championshipMode::onJigsawTriangleClosed()
{
    // 游戏被中断
    showGameInterruptedDialog();
}

void championshipMode::onJigsaw33RotateCompleted()
{
    // 标记当前拼图已完成
    isGameCompleted = true;
}

void championshipMode::onJigsaw33RotateClosed()
{
    // 游戏被中断
    showGameInterruptedDialog();
}

//游戏完全结束
void championshipMode::showGameCompletedDialog()
{
    // 保存记录
    if (saveRecord()) {
        qDebug() << "记录保存成功";
    } else {
        qDebug() << "记录保存失败";
    }  
    QMessageBox::information(this, "恭喜", "您已完成比赛！");
    gameRunning = false;
    setControlsEnabled(true);
}

void championshipMode::showGameInterruptedDialog()
{
    QMessageBox::information(this, "比赛中断", "已中断比赛，不记录时长");
    gameRunning = false;
    setControlsEnabled(true);
}

void championshipMode::setControlsEnabled(bool enabled)
{
    if (ui && ui->startButton) ui->startButton->setEnabled(enabled);
    if (ui && ui->chooseDifficulty) ui->chooseDifficulty->setEnabled(enabled);
}
