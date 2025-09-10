#include "jigsaw44.h"
#include "./JigsawPages/ui_jigsaw44.h"
#include <algorithm>
#include <random>
Jigsaw44::Jigsaw44(QString Address,QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Jigsaw44)
{
    photoAddress=Address;
    ui->setupUi(this);
    // 初始化计时器
    timer = new QTimer(this);
    elapsedTime = QTime(0, 0, 0);
    isTimerRunning = false;
    connect(timer, &QTimer::timeout, this, &Jigsaw44::updateTimer);

    pieces.resize(16, nullptr);
    targetLabels.resize(16, nullptr);
    setupTargetLabels();
    //间距坐标
    int location[16] = {10,40,70,100,130,160,190,220,250,280,310,340,370,400,430,460};
    //间距坐标的随机打乱
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(std::begin(location), std::end(location), g);

    for (int i = 0; i < pieces.size(); ++i) {
        pieces[i] = new JigsawPieceWidget(this);
        pieces[i]->setText(QString("拼图块 %1").arg(i + 1));
        pieces[i]->setGeometry(10, location[i], 100, 100);
        pieces[i]->setAlignment(Qt::AlignCenter);
        pieces[i]->setFrameStyle(QFrame::Box);
        pieces[i]->hide();
    }
    connectPiecesToTargets();
    //将拼图片的correct信号和验证函数关联
    foreach(JigsawPieceWidget* piece,pieces){
        connect(piece,&JigsawPieceWidget::correct,this,&Jigsaw44::searchAnswer);
    }
    // 初始化显示
    ui->timertxt->setText("等待开始...");
}

Jigsaw44::~Jigsaw44()
{
    delete ui;
    if (timer) {
        timer->stop();
        delete timer;
    }
}
// 更新计时器显示
void Jigsaw44::updateTimer()
{
    elapsedTime = elapsedTime.addSecs(1);
    QString timeText = elapsedTime.toString("mm:ss");
    ui->timertxt->setText(timeText);
}

//验证拼图是否完成
void Jigsaw44::searchAnswer(){
    foreach(JigsawPieceWidget* piece,pieces){
        if(piece->isCorrect==false) return;
    }
    //程序进展到这里说明拼图已经完成啦！
    endGame();
}

//拼图完成，结束游戏
void Jigsaw44::endGame(){
    // 停止计时器
    if (isTimerRunning) {
        timer->stop();
        isTimerRunning = false;
        // 显示最终用时
        QString finalTime = elapsedTime.toString("mm:ss");
        //游戏结束信号，发送信号为时间
        emit sendTime(finalTime);
        receiveTime(finalTime);
        QMessageBox::information(this, "恭喜",
                                 QString("拼图完成！\n用时: %1").arg(finalTime));
    }
}

//接受游戏用时
void Jigsaw44::receiveTime(QString time){
    qDebug() << time;
}

// 重写键盘事件处理
void Jigsaw44::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_S && event->modifiers() & Qt::ControlModifier) {
        // Ctrl+S 调试模式：直接结束游戏
        qDebug() << "调试模式：Ctrl+S 触发游戏结束";
        endGame();
    }
    QMainWindow::keyPressEvent(event);
}

//设置拼图放置区域
void Jigsaw44::setupTargetLabels()
{
    // 根据UI中的Label名称查找并存储
    targetLabels[0] = ui->Location1;
    targetLabels[1] = ui->Location2;
    targetLabels[2] = ui->Location3;
    targetLabels[3] = ui->Location4;
    targetLabels[4] = ui->Location5;
    targetLabels[5] = ui->Location6;
    targetLabels[6] = ui->Location7;
    targetLabels[7] = ui->Location8;
    targetLabels[8] = ui->Location9;
    targetLabels[9] = ui->Location10;
    targetLabels[10] = ui->Location11;
    targetLabels[11] = ui->Location12;
    targetLabels[12] = ui->Location13;
    targetLabels[13] = ui->Location14;
    targetLabels[14] = ui->Location15;
    targetLabels[15] = ui->Location16;
    foreach (QLabel* label, targetLabels) {
        if (label) {
            label->setFrameStyle(QFrame::Box);
            label->setStyleSheet("background-color: #f0f0f0; border: 2px dashed #ccc;");
            label->setAlignment(Qt::AlignCenter);
        }
    }
}

// 连接拼图块和应当放置的label位置
void Jigsaw44::connectPiecesToTargets()
{
    for (int i = 0; i < pieces.size(); ++i) {
        if (pieces[i] && i < targetLabels.size() && targetLabels[i]) {
            pieces[i]->m_correctLabel = targetLabels[i];
        }
    }
}

//开始游戏按钮
void Jigsaw44::on_uploadButton_clicked()
{
    ui->uploadButton->setEnabled(false);
    QString fileName = photoAddress;
    if (!fileName.isEmpty()) {
        if (loadImage(fileName)) {
            // 显示原始图片
            ui->originalLabel->setPixmap(QPixmap::fromImage(originalImage.scaled(
                ui->originalLabel->width(), ui->originalLabel->height(),
                Qt::KeepAspectRatio, Qt::SmoothTransformation)));
        }
    }

    // 启动计时器
    if (!isTimerRunning) {
        elapsedTime = QTime(0, 0, 0);
        timer->start(1000); // 每秒触发一次
        isTimerRunning = true;
        ui->timertxt->setText("00:00");
    }

    //分割图片的过程
    processImage();
    splitImage();
    savePieces();
    displayPieces();
}

bool Jigsaw44::loadImage(const QString &fileName)
{
    if (originalImage.load(fileName)) {
        return true;
    } else {
        QMessageBox::warning(this, tr("错误"), tr("无法加载图片: %1").arg(fileName));
        return false;
    }
}

void Jigsaw44::processImage()
{
    // 调整图片大小为400x400
    processedImage = originalImage.scaled(400, 400, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
}

void Jigsaw44::splitImage()
{
    imagePieces.clear();

    // 计算每个小块的大小
    int pieceWidth = processedImage.width() / 4;
    int pieceHeight = processedImage.height() / 4;

    // 分割图片
    for (int y = 0; y < 4; ++y) {
        for (int x = 0; x < 4; ++x) {
            QImage piece = processedImage.copy(
                x * pieceWidth,
                y * pieceHeight,
                pieceWidth,
                pieceHeight);
            imagePieces.append(piece);
        }
    }
}

void Jigsaw44::savePieces()
{
    // 创建缓存目录
    QDir cacheDir("./cache44");
    if (!cacheDir.exists()) {
        cacheDir.mkpath(".");
    }

    // 清空缓存目录
    cacheDir.setNameFilters(QStringList() << "*.*");
    cacheDir.setFilter(QDir::Files);
    foreach(QString dirFile, cacheDir.entryList()) {
        cacheDir.remove(dirFile);
    }

    // 保存每个小块
    for (int i = 0; i < imagePieces.size(); ++i) {
        QString fileName = cacheDir.filePath(QString::number(i + 1) + ".png");
        imagePieces[i].save(fileName, "PNG");
    }
}

void Jigsaw44::displayPieces()
{
    int i = 1;
    foreach(JigsawPieceWidget* piece, pieces){
        if (!piece) continue;
        piece->show();
        QString str = QString("cache44/%1.png").arg(i);
        QPixmap pixmap(str);
        if (!pixmap.isNull()) {
            piece->setPixmap(pixmap.scaled(piece->size(), Qt::KeepAspectRatio));
        } else {
            piece->setText(QString("图片 %1\n加载失败").arg(i));
        }
        i++;
    }
}


