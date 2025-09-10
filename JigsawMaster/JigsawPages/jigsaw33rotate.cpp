#include "jigsaw33rotate.h"
#include "./JigsawPages/ui_jigsaw33rotate.h"
#include <algorithm>
#include <random>
#include <QTransform>

Jigsaw33Rotate::Jigsaw33Rotate(QString Address, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Jigsaw33Rotate)
{
    photoAddress = Address;
    ui->setupUi(this);
    
    // 初始化计时器
    timer = new QTimer(this);
    elapsedTime = QTime(0, 0, 0);
    isTimerRunning = false;
    connect(timer, &QTimer::timeout, this, &Jigsaw33Rotate::updateTimer);

    pieces.resize(9, nullptr);
    targetLabels.resize(9, nullptr);
    pieceRotations.resize(9, RotationDirection::Normal); // 初始化旋转方向
    currentDraggingPiece = nullptr;
    
    setupTargetLabels();
    
    //间距坐标
    int location[9] = {10, 40, 70, 100, 130, 160, 190, 220, 250};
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
    foreach(JigsawPieceWidget* piece, pieces) {
        connect(piece, &JigsawPieceWidget::correct, this, &Jigsaw33Rotate::searchAnswer);
    }
    
    // 初始化显示
    ui->timertxt->setText("等待开始...");
}

Jigsaw33Rotate::~Jigsaw33Rotate()
{
    delete ui;
    if (timer) {
        timer->stop();
        delete timer;
    }
}

// 更新计时器显示
void Jigsaw33Rotate::updateTimer()
{
    elapsedTime = elapsedTime.addSecs(1);
    QString timeText = elapsedTime.toString("mm:ss");
    ui->timertxt->setText(timeText);
}

// 重写键盘事件处理
void Jigsaw33Rotate::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_S && event->modifiers() & Qt::ControlModifier) {
        // Ctrl+S 调试模式：直接结束游戏
        qDebug() << "调试模式：Ctrl+S 触发游戏结束";
        endGame();
    } else if (event->key() == Qt::Key_Space) {
        // 检查是否有正在拖拽的拼图块
        foreach(JigsawPieceWidget* piece, pieces) {
            if (piece && piece->isDragging()) {
                currentDraggingPiece = piece;
                rotateCurrentPiece();
                break;
            }
        }
    }
    QMainWindow::keyPressEvent(event);
}

// 旋转当前拖拽的拼图块
void Jigsaw33Rotate::rotateCurrentPiece()
{
    if (!currentDraggingPiece) return;
    
    // 找到当前拼图块的索引
    int pieceIndex = -1;
    for (int i = 0; i < pieces.size(); ++i) {
        if (pieces[i] == currentDraggingPiece) {
            pieceIndex = i;
            break;
        }
    }
    
    if (pieceIndex == -1) return;
    
    // 顺时针旋转到下一个方向
    pieceRotations[pieceIndex] = static_cast<RotationDirection>(
        (static_cast<int>(pieceRotations[pieceIndex]) + 1) % 4
    );
    
    // 应用旋转
    applyRotationToPiece(currentDraggingPiece, pieceRotations[pieceIndex]);
    
    qDebug() << "拼图块" << pieceIndex + 1 << "旋转到方向:" << static_cast<int>(pieceRotations[pieceIndex]);
}

// 应用旋转到指定拼图块
void Jigsaw33Rotate::applyRotationToPiece(JigsawPieceWidget* piece, RotationDirection direction)
{
    if (!piece) return;
    
    // 获取当前拼图块的索引
    int pieceIndex = -1;
    for (int i = 0; i < pieces.size(); ++i) {
        if (pieces[i] == piece) {
            pieceIndex = i;
            break;
        }
    }
    
    if (pieceIndex == -1 || pieceIndex >= imagePieces.size()) return;
    
    // 旋转图片
    QImage rotatedImage = rotateImage(imagePieces[pieceIndex], direction);
    
    // 设置旋转后的图片到拼图块
    QPixmap pixmap = QPixmap::fromImage(rotatedImage);
    if (!pixmap.isNull()) {
        piece->setPixmap(pixmap.scaled(piece->size(), Qt::KeepAspectRatio));
    }
}

// 旋转图片
QImage Jigsaw33Rotate::rotateImage(const QImage& image, RotationDirection direction)
{
    QTransform transform;
    
    switch (direction) {
        case RotationDirection::Normal:
            return image; // 不旋转
        case RotationDirection::Rotate90:
            transform.rotate(90);
            break;
        case RotationDirection::Rotate180:
            transform.rotate(180);
            break;
        case RotationDirection::Rotate270:
            transform.rotate(270);
            break;
    }
    
    return image.transformed(transform, Qt::SmoothTransformation);
}

// 获取随机旋转方向
RotationDirection Jigsaw33Rotate::getRandomRotation()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 3);
    return static_cast<RotationDirection>(dis(gen));
}

// 检查拼图块在目标位置的旋转是否正确
bool Jigsaw33Rotate::isCorrectRotation(JigsawPieceWidget* piece, QLabel* target)
{
    if (!piece || !target) return false;
    
    // 找到拼图块的索引
    int pieceIndex = -1;
    for (int i = 0; i < pieces.size(); ++i) {
        if (pieces[i] == piece) {
            pieceIndex = i;
            break;
        }
    }
    
    if (pieceIndex == -1) return false;
    
    // 找到目标标签的索引
    int targetIndex = -1;
    for (int i = 0; i < targetLabels.size(); ++i) {
        if (targetLabels[i] == target) {
            targetIndex = i;
            break;
        }
    }
    
    if (targetIndex == -1) return false;
    
    // 检查位置和旋转方向是否都正确
    // 位置正确：拼图块索引 == 目标标签索引
    // 旋转正确：拼图块旋转方向 == Normal（0度）
    bool positionCorrect = (pieceIndex == targetIndex);
    bool rotationCorrect = (pieceRotations[pieceIndex] == RotationDirection::Normal);
    
    return positionCorrect && rotationCorrect;
}

//验证拼图是否完成
void Jigsaw33Rotate::searchAnswer()
{
    foreach(JigsawPieceWidget* piece, pieces) {
        if (!piece->isCorrect) return;
    }
    
    // 额外检查：所有拼图块是否都在正确位置且旋转方向正确
    for (int i = 0; i < pieces.size(); ++i) {
        if (!pieces[i] || !targetLabels[i]) return;
        
        // 检查拼图块是否在正确位置
        if (pieces[i]->m_correctLabel != targetLabels[i]) return;
        
        // 检查旋转方向是否正确（应该是Normal方向）
        if (pieceRotations[i] != RotationDirection::Normal) return;
    }
    
    //程序进展到这里说明拼图已经完成啦！
    endGame();
}

//拼图完成，结束游戏
void Jigsaw33Rotate::endGame()
{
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
void Jigsaw33Rotate::receiveTime(QString time)
{
    qDebug() << time;
}

//设置拼图放置区域
void Jigsaw33Rotate::setupTargetLabels()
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
    
    foreach (QLabel* label, targetLabels) {
        if (label) {
            label->setFrameStyle(QFrame::Box);
            label->setStyleSheet("background-color: #f0f0f0; border: 2px dashed #ccc;");
            label->setAlignment(Qt::AlignCenter);
        }
    }
}

// 连接拼图块和应当放置的label位置
void Jigsaw33Rotate::connectPiecesToTargets()
{
    for (int i = 0; i < pieces.size(); ++i) {
        if (pieces[i] && i < targetLabels.size() && targetLabels[i]) {
            pieces[i]->m_correctLabel = targetLabels[i];
        }
    }
}

//开始游戏按钮
void Jigsaw33Rotate::on_uploadButton_clicked()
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

bool Jigsaw33Rotate::loadImage(const QString &fileName)
{
    if (originalImage.load(fileName)) {
        return true;
    } else {
        QMessageBox::warning(this, tr("错误"), tr("无法加载图片: %1").arg(fileName));
        return false;
    }
}

void Jigsaw33Rotate::processImage()
{
    // 调整图片大小为300x300
    processedImage = originalImage.scaled(300, 300, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
}

void Jigsaw33Rotate::splitImage()
{
    imagePieces.clear();

    // 计算每个小块的大小
    int pieceWidth = processedImage.width() / 3;
    int pieceHeight = processedImage.height() / 3;

    // 分割图片
    for (int y = 0; y < 3; ++y) {
        for (int x = 0; x < 3; ++x) {
            QImage piece = processedImage.copy(
                x * pieceWidth,
                y * pieceHeight,
                pieceWidth,
                pieceHeight);
            imagePieces.append(piece);
        }
    }
}

void Jigsaw33Rotate::savePieces()
{
    // 创建缓存目录
    QDir cacheDir("./cache33rotate");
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

void Jigsaw33Rotate::displayPieces()
{
    int i = 1;
    foreach(JigsawPieceWidget* piece, pieces) {
        if (!piece) continue;
        piece->show();
        
        // 为每个拼图块随机分配旋转方向
        pieceRotations[i-1] = getRandomRotation();
        
        QString str = QString("cache33rotate/%1.png").arg(i);
        QPixmap pixmap(str);
        if (!pixmap.isNull()) {
            // 应用随机旋转
            QImage rotatedImage = rotateImage(QImage(str), pieceRotations[i-1]);
            QPixmap rotatedPixmap = QPixmap::fromImage(rotatedImage);
            piece->setPixmap(rotatedPixmap.scaled(piece->size(), Qt::KeepAspectRatio));
        } else {
            piece->setText(QString("图片 %1\n加载失败").arg(i));
        }
        i++;
    }
    
    qDebug() << "拼图块初始旋转方向:";
    for (int j = 0; j < pieceRotations.size(); ++j) {
        qDebug() << "拼图块" << j + 1 << ":" << static_cast<int>(pieceRotations[j]);
    }
}
