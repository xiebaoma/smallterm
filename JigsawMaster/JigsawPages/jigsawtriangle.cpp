#include "jigsawtriangle.h"
#include "./JigsawPages/ui_jigsawtriangle.h"
#include <algorithm>
#include <random>

JigsawTriangle::JigsawTriangle(QString Address, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::JigsawTriangle)
{
    photoAddress = Address;
    ui->setupUi(this);

    // 初始化计时器
    timer = new QTimer(this);
    elapsedTime = QTime(0, 0, 0);
    isTimerRunning = false;
    connect(timer, &QTimer::timeout, this, &JigsawTriangle::updateTimer);

    pieces.resize(16, nullptr);
    targetLabels.resize(16, nullptr);
    setupTargetLabels();

    //间距坐标 - 为16个三角形拼图块安排位置
    int location[16] = {10,40,70,100,130,160,190,220,250,280,310,340,370,400,430,460};
    //间距坐标的随机打乱
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(std::begin(location), std::end(location), g);

    for (int i = 0; i < pieces.size(); ++i) {
        pieces[i] = new JigsawPieceWidget(this);
        pieces[i]->setText(QString("三角形 %1").arg(i + 1));
        // 所有拼图块都是200x200的正方形，因为每个三角形占据一个完整的正方形区域
        pieces[i]->setGeometry(10, location[i], 200, 200);
        pieces[i]->setAlignment(Qt::AlignCenter);
        // 移除边框，让三角形看起来更自然
        pieces[i]->setFrameStyle(QFrame::NoFrame);
        // 设置透明背景，确保三角形形状清晰可见
        pieces[i]->setStyleSheet("background-color: transparent; color: white; font-weight: bold;");
        pieces[i]->hide();
    }
    connectPiecesToTargets();
    //将拼图片的correct信号和验证函数关联
    foreach(JigsawPieceWidget* piece, pieces){
        connect(piece, &JigsawPieceWidget::correct, this, &JigsawTriangle::searchAnswer);
    }
    // 初始化显示
    ui->timertxt->setText("等待开始...");
}

JigsawTriangle::~JigsawTriangle()
{
    delete ui;
    if (timer) {
        timer->stop();
        delete timer;
    }
}

// 更新计时器显示
void JigsawTriangle::updateTimer()
{
    elapsedTime = elapsedTime.addSecs(1);
    QString timeText = elapsedTime.toString("mm:ss");
    ui->timertxt->setText(timeText);
}

//验证拼图是否完成
void JigsawTriangle::searchAnswer(){
    qDebug() << "=== 检查拼图完成状态 ===";
    int correctCount = 0;
    
    // 定义每个拼图块应该在的正确位置
    QPoint correctPositions[16] = {
        // 左上正方形 (350, 150)
        QPoint(350, 150), QPoint(350, 150), QPoint(350, 150), QPoint(350, 150),
        // 右上正方形 (550, 150)
        QPoint(550, 150), QPoint(550, 150), QPoint(550, 150), QPoint(550, 150),
        // 左下正方形 (350, 350)
        QPoint(350, 350), QPoint(350, 350), QPoint(350, 350), QPoint(350, 350),
        // 右下正方形 (550, 350)
        QPoint(550, 350), QPoint(550, 350), QPoint(550, 350), QPoint(550, 350)
    };
    
    for(int i = 0; i < pieces.size(); ++i){
        JigsawPieceWidget* piece = pieces[i];
        if(piece) {
            QPoint piecePos = piece->pos();
            QPoint expectedPos = correctPositions[i];
            int distance = QPoint(piecePos - expectedPos).manhattanLength();
            
            qDebug() << "拼图块" << i << "位置:" << piecePos << "期望位置:" << expectedPos << "距离:" << distance;
            
            // 如果拼图块在正确位置附近（允许一定的误差）
            bool isInCorrectPosition = distance < 20; // 20像素的容错范围
            
            if(isInCorrectPosition) {
                correctCount++;
                qDebug() << "拼图块" << i << "在正确位置";
            } else {
                qDebug() << "拼图块" << i << "不在正确位置，停止检查";
                return;
            }
        }
    }
    //程序进展到这里说明拼图已经完成啦！
    qDebug() << "所有" << correctCount << "个拼图块都在正确位置！游戏完成！";
    endGame();
}

//拼图完成，结束游戏
void JigsawTriangle::endGame(){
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
                                 QString("三角形拼图完成！\n用时: %1").arg(finalTime));
    }
    this->close();
}

//接受游戏用时
void JigsawTriangle::receiveTime(QString time){
    qDebug() << time;
}

// 重写键盘事件处理
void JigsawTriangle::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_S && event->modifiers() & Qt::ControlModifier) {
        // Ctrl+S 调试模式：直接结束游戏
        qDebug() << "调试模式：Ctrl+S 触发游戏结束";
        endGame();
    }
    QMainWindow::keyPressEvent(event);
}

//设置拼图放置区域
void JigsawTriangle::setupTargetLabels()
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
    
    // 根据UI设计中的注释，定义每个Location的三角形类型
    // 0=上, 1=右, 2=下, 3=左
    int triangleTypes[16] = {
        0, 1, 2, 3,  // Location1-4: 上右下左
        0, 1, 2, 3,  // Location5-8: 上右下左  
        0, 1, 2, 3,  // Location9-12: 上右下左
        0, 1, 2, 3   // Location13-16: 上右下左
    };
    
    for (int i = 0; i < targetLabels.size(); ++i) {
        QLabel* label = targetLabels[i];
        if (label) {
            label->setFrameStyle(QFrame::NoFrame);
            // 设置透明背景，让我们自定义绘制三角形
            label->setStyleSheet("background-color: transparent;");
            label->setAlignment(Qt::AlignCenter);
            
            // 使用正确的三角形类型
            int triangleType = triangleTypes[i];
            setTargetLabelTriangleMask(label, triangleType);
            
            // 为标签安装事件过滤器，用于绘制三角形轮廓背景
            label->installEventFilter(this);
            
            // 存储三角形类型信息
            label->setProperty("triangleType", triangleType);
            
            qDebug() << "设置" << label->objectName() << "为三角形类型" << triangleType;
        }
    }
}

// 连接拼图块和应当放置的label位置
void JigsawTriangle::connectPiecesToTargets()
{
    for (int i = 0; i < pieces.size(); ++i) {
        if (pieces[i] && i < targetLabels.size() && targetLabels[i]) {
            pieces[i]->m_correctLabel = targetLabels[i];
            qDebug() << "拼图块" << i << "连接到目标" << targetLabels[i]->objectName();
        }
    }
}

//开始游戏按钮
void JigsawTriangle::on_uploadButton_clicked()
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

bool JigsawTriangle::loadImage(const QString &fileName)
{
    if (originalImage.load(fileName)) {
        return true;
    } else {
        QMessageBox::warning(this, tr("错误"), tr("无法加载图片: %1").arg(fileName));
        return false;
    }
}

void JigsawTriangle::processImage()
{
    // 调整图片大小为200x200，适合三角形切割
    processedImage = originalImage.scaled(400, 400, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
}

void JigsawTriangle::splitImage()
{
    imagePieces.clear();

    // 先将图片分成2x2的四个正方形
    int squareWidth = processedImage.width() / 2;  // 200像素
    int squareHeight = processedImage.height() / 2; // 200像素

    // 分割成4个正方形，然后每个正方形分成4个直角三角形（通过两条对角线）
    for (int y = 0; y < 2; ++y) {
        for (int x = 0; x < 2; ++x) {
            // 获取当前正方形
            QImage square = processedImage.copy(
                x * squareWidth,
                y * squareHeight,
                squareWidth,
                squareHeight);

            // 每个正方形通过两条对角线分成4个直角三角形
            // 直角分别朝向左上、右上、右下、左下
            imagePieces.append(createTriangleImage(square, 0)); // 直角朝左上
            imagePieces.append(createTriangleImage(square, 1)); // 直角朝右上
            imagePieces.append(createTriangleImage(square, 2)); // 直角朝右下
            imagePieces.append(createTriangleImage(square, 3)); // 直角朝左下
        }
    }
}

// 创建三角形图片的辅助函数
QImage JigsawTriangle::createTriangleImage(const QImage &sourceImage, int triangleType)
{
    int width = sourceImage.width();
    int height = sourceImage.height();
    
    // 所有三角形都是200x200的正方形，因为它们共享同一个正方形区域
    int triangleSize = 200;
    
    QImage triangleImage(triangleSize, triangleSize, QImage::Format_ARGB32);
    triangleImage.fill(Qt::transparent);
    
    QPainter painter(&triangleImage);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // 将整个正方形绘制到画布上
    painter.drawImage(QRect(0, 0, triangleSize, triangleSize), sourceImage, QRect(0, 0, width, height));
    
    // 创建三角形遮罩
    QImage mask(triangleSize, triangleSize, QImage::Format_ARGB32);
    mask.fill(Qt::transparent);
    
    QPainter maskPainter(&mask);
    maskPainter.setRenderHint(QPainter::Antialiasing);
    maskPainter.setBrush(Qt::white);
    
    // 创建三角形路径，每个三角形是正方形的1/4
    QPolygon triangle;
    int centerX = triangleSize / 2;
    int centerY = triangleSize / 2;
    
    switch (triangleType) {
        case 0: // 上三角形：从中心到上边的三角形
            triangle << QPoint(0, 0) << QPoint(triangleSize, 0) << QPoint(centerX, centerY);
            break;
        case 1: // 右三角形：从中心到右边的三角形
            triangle << QPoint(triangleSize, 0) << QPoint(triangleSize, triangleSize) << QPoint(centerX, centerY);
            break;
        case 2: // 下三角形：从中心到下边的三角形
            triangle << QPoint(triangleSize, triangleSize) << QPoint(0, triangleSize) << QPoint(centerX, centerY);
            break;
        case 3: // 左三角形：从中心到左边的三角形
            triangle << QPoint(0, triangleSize) << QPoint(0, 0) << QPoint(centerX, centerY);
            break;
    }
    
    maskPainter.drawPolygon(triangle);
    maskPainter.end();
    
    // 应用遮罩
    for (int y = 0; y < triangleSize; ++y) {
        for (int x = 0; x < triangleSize; ++x) {
            if (mask.pixelColor(x, y).alpha() == 0) {
                triangleImage.setPixelColor(x, y, Qt::transparent);
            }
        }
    }
    
    painter.end();
    
    qDebug() << "创建三角形类型" << triangleType << "大小:" << triangleImage.size() << "是否为空:" << triangleImage.isNull();
    
    return triangleImage;
}

// 为目标标签设置三角形遮罩
void JigsawTriangle::setTargetLabelTriangleMask(QLabel* label, int triangleType)
{
    if (!label) return;
    
    int width = label->width();
    int height = label->height();
    
    // 创建遮罩
    QBitmap mask(width, height);
    mask.clear();
    
    QPainter painter(&mask);
    painter.setBrush(Qt::color1);
    painter.setPen(Qt::color1);
    
    // 根据三角形类型创建三角形路径
    QPolygon triangle;
    int centerX = width / 2;
    int centerY = height / 2;
    
    switch (triangleType) {
        case 0: // 上三角形：从中心到上边的三角形
            triangle << QPoint(0, 0) << QPoint(width, 0) << QPoint(centerX, centerY);
            break;
        case 1: // 右三角形：从中心到右边的三角形
            triangle << QPoint(width, 0) << QPoint(width, height) << QPoint(centerX, centerY);
            break;
        case 2: // 下三角形：从中心到下边的三角形
            triangle << QPoint(width, height) << QPoint(0, height) << QPoint(centerX, centerY);
            break;
        case 3: // 左三角形：从中心到左边的三角形
            triangle << QPoint(0, height) << QPoint(0, 0) << QPoint(centerX, centerY);
            break;
    }
    
    painter.drawPolygon(triangle);
    painter.end();
    
    // 应用遮罩到标签
    label->setMask(mask);
}

void JigsawTriangle::savePieces()
{
    // 获取应用程序目录
    QString appDir = QCoreApplication::applicationDirPath();
    qDebug() << "应用程序目录:" << appDir;
    qDebug() << "当前工作目录:" << QDir::currentPath();
    
    // 在应用程序目录下创建缓存目录
    QDir appDirObj(appDir);
    QString cacheDirPath = appDirObj.filePath("cacheTriangle");
    QDir cacheDir(cacheDirPath);
    
    if (!cacheDir.exists()) {
        bool created = cacheDir.mkpath(".");
        qDebug() << "创建缓存目录:" << cacheDir.absolutePath() << "结果:" << created;
    }

    // 清空缓存目录
    cacheDir.setNameFilters(QStringList() << "*.*");
    cacheDir.setFilter(QDir::Files);
    foreach(QString dirFile, cacheDir.entryList()) {
        cacheDir.remove(dirFile);
    }

    qDebug() << "准备保存" << imagePieces.size() << "个三角形图片到" << cacheDir.absolutePath();
    
    // 保存每个三角形
    for (int i = 0; i < imagePieces.size(); ++i) {
        QString fileName = cacheDir.filePath(QString::number(i + 1) + ".png");
        bool saved = imagePieces[i].save(fileName, "PNG");
        qDebug() << "保存三角形" << (i + 1) << "到" << fileName << "结果:" << saved;
        qDebug() << "图片大小:" << imagePieces[i].size() << "是否为空:" << imagePieces[i].isNull();
        
        // 验证文件是否真的被创建
        QFile file(fileName);
        qDebug() << "文件" << fileName << "是否存在:" << file.exists() << "大小:" << file.size();
    }
}

void JigsawTriangle::displayPieces()
{
    qDebug() << "开始显示" << pieces.size() << "个三角形拼图块";
    
    // 获取应用程序目录下的缓存目录
    QString appDir = QCoreApplication::applicationDirPath();
    QDir appDirObj(appDir);
    QString cacheDirPath = appDirObj.filePath("cacheTriangle");
    QDir cacheDir(cacheDirPath);
    
    qDebug() << "缓存目录:" << cacheDir.absolutePath();
    
    int i = 1;
    foreach(JigsawPieceWidget* piece, pieces){
        if (!piece) continue;
        piece->show();
        
        // 使用与保存时相同的路径
        QString fileName = cacheDir.filePath(QString::number(i) + ".png");
        qDebug() << "尝试加载图片:" << fileName;
        
        QPixmap pixmap(fileName);
        if (!pixmap.isNull()) {
            // 所有三角形都是200x200的正方形
            QSize targetSize(200, 200);
            
            piece->setPixmap(pixmap.scaled(targetSize, Qt::KeepAspectRatio, Qt::SmoothTransformation));
            qDebug() << "成功加载三角形" << i << "图片大小:" << pixmap.size() << "目标大小:" << targetSize;
            
            // 为每个拼图块设置对应的三角形遮罩
            // 使用与目标标签相同的三角形类型分配
            int triangleTypes[16] = {
                0, 1, 2, 3,  // 拼图块1-4: 上右下左
                0, 1, 2, 3,  // 拼图块5-8: 上右下左  
                0, 1, 2, 3,  // 拼图块9-12: 上右下左
                0, 1, 2, 3   // 拼图块13-16: 上右下左
            };
            int currentTriangleType = triangleTypes[i - 1];
            piece->setTriangleMask(currentTriangleType);
            qDebug() << "为拼图块" << i << "设置三角形遮罩，类型:" << currentTriangleType;
        } else {
            piece->setText(QString("三角形 %1\n加载失败").arg(i));
            qDebug() << "加载失败:" << fileName;
            // 检查文件是否存在
            QFile file(fileName);
            qDebug() << "文件是否存在:" << file.exists();
        }
        i++;
    }
}

// 事件过滤器实现，用于自定义绘制目标标签
bool JigsawTriangle::eventFilter(QObject *obj, QEvent *event)
{
    if (event->type() == QEvent::Paint) {
        QLabel* label = qobject_cast<QLabel*>(obj);
        if (label && label->objectName().startsWith("Location")) {
            // 获取三角形类型
            int triangleType = label->property("triangleType").toInt();
            
            QPainter painter(label);
            painter.setRenderHint(QPainter::Antialiasing);
            
            // 使用标签的实际尺寸
            int width = label->width();
            int height = label->height();
            int centerX = width / 2;
            int centerY = height / 2;
            
            // 绘制三角形背景和边框
            QPolygon triangle;
            switch (triangleType) {
                case 0: // 上三角形：从中心到上边的三角形
                    triangle << QPoint(0, 0) << QPoint(width, 0) << QPoint(centerX, centerY);
                    break;
                case 1: // 右三角形：从中心到右边的三角形
                    triangle << QPoint(width, 0) << QPoint(width, height) << QPoint(centerX, centerY);
                    break;
                case 2: // 下三角形：从中心到下边的三角形
                    triangle << QPoint(width, height) << QPoint(0, height) << QPoint(centerX, centerY);
                    break;
                case 3: // 左三角形：从中心到左边的三角形
                    triangle << QPoint(0, height) << QPoint(0, 0) << QPoint(centerX, centerY);
                    break;
            }
            
            // 绘制半透明背景
            painter.setBrush(QBrush(QColor(200, 200, 255, 60))); // 淡蓝色半透明背景
            painter.setPen(QPen(QColor(100, 100, 100, 150), 1, Qt::SolidLine));
            painter.drawPolygon(triangle);
            
            // 绘制虚线边框
            QPen dashedPen(QColor(80, 80, 80, 200), 2, Qt::DashLine);
            painter.setPen(dashedPen);
            painter.drawPolygon(triangle);
            
            // 只在Location1处绘制整个2x2网格的指示器
            QString labelName = label->objectName();
            if (labelName == "Location1") {
                
                // 绘制2x2网格结构
                QPen gridPen(QColor(120, 120, 120, 180), 2, Qt::SolidLine);
                painter.setPen(gridPen);
                
                // 绘制2x2网格的外边框 (400x400像素)
                QRect outerRect(0, 0, 400, 400);
                painter.drawRect(outerRect);
                
                // 绘制网格分割线
                painter.drawLine(200, 0, 200,400);   // 垂直分割线
                painter.drawLine(0, 200, 400, 200);   // 水平分割线
                
                // 在每个100x100的正方形中绘制对角线，显示三角形分割
                QPen diagonalPen(QColor(100, 100, 100, 120), 1, Qt::DashLine);
                painter.setPen(diagonalPen);
                
                // 左上正方形的对角线
                painter.drawLine(0, 0, 200, 200);     // 左上到右下
                painter.drawLine(0, 200, 200, 0);     // 左下到右上
                
                // 右上正方形的对角线
                painter.drawLine(200, 0, 400, 200);   // 左上到右下
                painter.drawLine(200, 200, 400, 0);   // 左下到右上
                
                // 左下正方形的对角线
                painter.drawLine(0, 200, 200, 400);   // 左上到右下
                painter.drawLine(0, 400, 200, 200);   // 左下到右上
                
                // 右下正方形的对角线
                painter.drawLine(200, 200, 400, 400); // 左上到右下
                painter.drawLine(200, 400, 400, 400); // 左下到右上
            }
            
            return true; // 事件已处理
        }
    }
    
    // 调用父类的事件过滤器
    return QMainWindow::eventFilter(obj, event);
}
