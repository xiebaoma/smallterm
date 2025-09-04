#include "jigsaw33.h"
#include "ui_jigsaw33.h"
Jigsaw33::Jigsaw33(QString Address,QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Jigsaw33)
{
    photoAddress=Address;
    ui->setupUi(this);
    pieces.resize(9, nullptr);
    targetLabels.resize(9, nullptr);
    setupTargetLabels();
    int location = 10;
    for (int i = 0; i < pieces.size(); ++i) {
        pieces[i] = new JigsawPieceWidget(this);
        pieces[i]->setText(QString("拼图块 %1").arg(i + 1));
        pieces[i]->setGeometry(10, location, 100, 100);
        location += 30; // 增加间距避免重叠
        pieces[i]->setAlignment(Qt::AlignCenter);
        pieces[i]->setFrameStyle(QFrame::Box);
        pieces[i]->hide();
    }
    connectPiecesToTargets();
}

Jigsaw33::~Jigsaw33()
{
    delete ui;
}

void Jigsaw33::setupTargetLabels()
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

// 连接拼图块和目标Label
void Jigsaw33::connectPiecesToTargets()
{
    for (int i = 0; i < pieces.size(); ++i) {
        if (pieces[i] && i < targetLabels.size() && targetLabels[i]) {
            pieces[i]->setTargetLabel(targetLabels[i]);
        }
    }
}
void Jigsaw33::on_uploadButton_clicked()
{
    QString fileName = photoAddress;
    if (!fileName.isEmpty()) {
        if (loadImage(fileName)) {
            // 显示原始图片
            ui->originalLabel->setPixmap(QPixmap::fromImage(originalImage.scaled(
                ui->originalLabel->width(), ui->originalLabel->height(),
                Qt::KeepAspectRatio, Qt::SmoothTransformation)));
        }
    }
    //分割图片的过程
    processImage();
    splitImage();
    savePieces();
    displayPieces();
}

bool Jigsaw33::loadImage(const QString &fileName)
{
    if (originalImage.load(fileName)) {
        return true;
    } else {
        QMessageBox::warning(this, tr("错误"), tr("无法加载图片: %1").arg(fileName));
        return false;
    }
}

void Jigsaw33::processImage()
{
    // 调整图片大小为300x300
    processedImage = originalImage.scaled(300, 300, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
}

void Jigsaw33::splitImage()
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

void Jigsaw33::savePieces()
{
    // 创建缓存目录
    QDir cacheDir("./cache33");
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

void Jigsaw33::displayPieces()
{
    int i = 1;
    foreach(JigsawPieceWidget* piece, pieces){
        if (!piece) continue;
        piece->show();
        QString str = QString("cache33/%1.png").arg(i);
        QPixmap pixmap(str);
        if (!pixmap.isNull()) {
            piece->setPixmap(pixmap.scaled(piece->size(), Qt::KeepAspectRatio));
        } else {
            piece->setText(QString("图片 %1\n加载失败").arg(i));
        }
        i++;
    }
}
