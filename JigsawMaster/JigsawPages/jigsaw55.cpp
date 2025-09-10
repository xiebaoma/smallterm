#include "jigsaw55.h"
#include "./JigsawPages/ui_jigsaw55.h"
#include <algorithm>
#include <random>
Jigsaw55::Jigsaw55(QString Address,QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Jigsaw55)
{
    photoAddress=Address;
    ui->setupUi(this);
    // 初始化计时器
    timer = new QTimer(this);
    elapsedTime = QTime(0, 0, 0);
    isTimerRunning = false;
    connect(timer, &QTimer::timeout, this, &Jigsaw55::updateTimer);

    pieces.resize(25, nullptr);
    targetLabels.resize(25, nullptr);
    setupTargetLabels();
    
    // 两列布局：13,12个拼图块
    // 第一列：13个拼图块，y坐标从10开始，每个间隔30
    int column1Y[13] = {10, 40, 70, 100, 130, 160, 190, 220, 250, 280, 310, 340, 370};
    // 第二列：12个拼图块，y坐标从10开始，每个间隔30
    int column2Y[12] = {10, 40, 70, 100, 130, 160, 190, 220, 250, 280, 310, 340};
    
    // 随机打乱每列的位置
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(std::begin(column1Y), std::end(column1Y), g);
    std::shuffle(std::begin(column2Y), std::end(column2Y), g);

    for (int i = 0; i < pieces.size(); ++i) {
        pieces[i] = new JigsawPieceWidget(this);
        pieces[i]->setText(QString("拼图块 %1").arg(i + 1));
        
        // 根据索引确定列和位置
        int x, y;
        if (i < 13) {
            // 第一列：13个拼图块
            x = 10;
            y = column1Y[i];
        } else {
            // 第二列：12个拼图块
            x = 100;
            y = column2Y[i - 13];
        }
        
        pieces[i]->setGeometry(x, y, 80, 80);
        pieces[i]->setAlignment(Qt::AlignCenter);
        pieces[i]->setFrameStyle(QFrame::Box);
        pieces[i]->hide();
    }
    connectPiecesToTargets();
    //将拼图片的correct信号和验证函数关联
    foreach(JigsawPieceWidget* piece,pieces){
        connect(piece,&JigsawPieceWidget::correct,this,&Jigsaw55::searchAnswer);
    }
    // 初始化显示
    ui->timertxt->setText("等待开始...");
}

Jigsaw55::~Jigsaw55()
{
    delete ui;
    if (timer) {
        timer->stop();
        delete timer;
    }
}
// 更新计时器显示
void Jigsaw55::updateTimer()
{
    elapsedTime = elapsedTime.addSecs(1);
    QString timeText = elapsedTime.toString("mm:ss");
    ui->timertxt->setText(timeText);
}

//验证拼图是否完成
void Jigsaw55::searchAnswer(){
    foreach(JigsawPieceWidget* piece,pieces){
        if(piece->isCorrect==false) return;
    }
    //程序进展到这里说明拼图已经完成啦！
    endGame();
}

//拼图完成，结束游戏
void Jigsaw55::endGame(){
    // 停止计时器
    if (isTimerRunning) {
        timer->stop();
        isTimerRunning = false;
        // 显示最终用时
        QString finalTime = elapsedTime.toString("mm:ss");
        //游戏结束信号，发送信号为时间
        emit sendTime(finalTime);
        //游戏内接收用时
        receiveTime(finalTime);
        QMessageBox::information(this, "恭喜",
                                 QString("拼图完成！\n用时: %1").arg(finalTime));
    }
    this->close();
}

//接受游戏用时
void Jigsaw55::receiveTime(QString time){
    qDebug() << time;
}

// 重写键盘事件处理
void Jigsaw55::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_S && event->modifiers() & Qt::ControlModifier) {
        // Ctrl+S 调试模式：直接结束游戏
        qDebug() << "调试模式：Ctrl+S 触发游戏结束";
        endGame();
    }
    QMainWindow::keyPressEvent(event);
}

//设置拼图放置区域
void Jigsaw55::setupTargetLabels()
{
    // 根据UI中的Label名称查找并存储 - 5x5需要25个位置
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
    targetLabels[16] = ui->Location17;
    targetLabels[17] = ui->Location18;
    targetLabels[18] = ui->Location19;
    targetLabels[19] = ui->Location20;
    targetLabels[20] = ui->Location21;
    targetLabels[21] = ui->Location22;
    targetLabels[22] = ui->Location23;
    targetLabels[23] = ui->Location24;
    targetLabels[24] = ui->Location25;
    
    
    foreach (QLabel* label, targetLabels) {
        if (label) {
            label->setFrameStyle(QFrame::Box);
            label->setStyleSheet("background-color: #f0f0f0; border: 2px dashed #ccc;");
            label->setAlignment(Qt::AlignCenter);
        }
    }
}

// 连接拼图块和应当放置的label位置
void Jigsaw55::connectPiecesToTargets()
{
    for (int i = 0; i < pieces.size(); ++i) {
        if (pieces[i] && i < targetLabels.size() && targetLabels[i]) {
            pieces[i]->m_correctLabel = targetLabels[i];
        }
    }
}

//开始游戏按钮
void Jigsaw55::on_uploadButton_clicked()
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

bool Jigsaw55::loadImage(const QString &fileName)
{
    if (originalImage.load(fileName)) {
        return true;
    } else {
        QMessageBox::warning(this, tr("错误"), tr("无法加载图片: %1").arg(fileName));
        return false;
    }
}

void Jigsaw55::processImage()
{
    // 调整图片大小为500x500 (5x5需要更大的图片)
    processedImage = originalImage.scaled(500, 500, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
}

void Jigsaw55::splitImage()
{
    imagePieces.clear();

    // 计算每个小块的大小 - 5x5分割
    int pieceWidth = processedImage.width() / 5;
    int pieceHeight = processedImage.height() / 5;

    // 分割图片
    for (int y = 0; y < 5; ++y) {
        for (int x = 0; x < 5; ++x) {
            QImage piece = processedImage.copy(
                x * pieceWidth,
                y * pieceHeight,
                pieceWidth,
                pieceHeight);
            imagePieces.append(piece);
        }
    }
}

void Jigsaw55::savePieces()
{
    // 创建缓存目录
    QDir cacheDir("./cache55");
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

void Jigsaw55::displayPieces()
{
    int i = 1;
    foreach(JigsawPieceWidget* piece, pieces){
        if (!piece) continue;
        piece->show();
        QString str = QString("cache55/%1.png").arg(i);
        QPixmap pixmap(str);
        if (!pixmap.isNull()) {
            piece->setPixmap(pixmap.scaled(piece->size(), Qt::KeepAspectRatio));
        } else {
            piece->setText(QString("图片 %1\n加载失败").arg(i));
        }
        i++;
    }
}
