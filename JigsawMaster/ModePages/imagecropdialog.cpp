#include "imagecropdialog.h"
#include <QApplication>
#include <QScreen>
#include <QMessageBox>
#include <QPen>
#include <QBrush>
#include <QDebug>

ImageCropDialog::ImageCropDialog(const QPixmap &originalPixmap, QWidget *parent)
    : QDialog(parent)
    , originalPixmap(originalPixmap)
    , cropSize(500)
    , cropAccepted(false)
{
    setWindowTitle("裁剪图片为正方形");
    setModal(true);

    // 设置对话框大小
    resize(1000, 700);

    setupUI();
    setupConnections();

    // 初始化裁剪区域
    cropWidget->setOriginalPixmap(originalPixmap);
    cropWidget->setCropSize(cropSize);

    updateCropPreview();
}

ImageCropDialog::~ImageCropDialog()
{
}

void ImageCropDialog::setupUI()
{
    mainLayout = new QVBoxLayout(this);
    contentLayout = new QHBoxLayout();

    // 创建裁剪组件
    cropWidget = new ImageCropWidget(this);
    scrollArea = new QScrollArea(this);
    scrollArea->setWidget(cropWidget);
    scrollArea->setWidgetResizable(true);
    scrollArea->setMinimumSize(600, 500);

    // 创建控制面板
    setupControlPanel();

    // 布局
    contentLayout->addWidget(scrollArea, 2);
    contentLayout->addWidget(controlGroupBox, 1);

    mainLayout->addLayout(contentLayout);

    // 按钮布局
    buttonLayout = new QHBoxLayout();

    acceptButton = new QPushButton("确定裁剪", this);
    acceptButton->setMinimumSize(100, 35);
    acceptButton->setStyleSheet("QPushButton { "
                                "font-size: 14px; "
                                "background-color: #27ae60; "
                                "color: white; "
                                "border: none; "
                                "border-radius: 6px; "
                                "padding: 8px 16px; "
                                "} "
                                "QPushButton:hover { "
                                "background-color: #229954; "
                                "} "
                                "QPushButton:pressed { "
                                "background-color: #1e8449; "
                                "}");

    cancelButton = new QPushButton("取消", this);
    cancelButton->setMinimumSize(100, 35);
    cancelButton->setStyleSheet("QPushButton { "
                                "font-size: 14px; "
                                "background-color: #95a5a6; "
                                "color: white; "
                                "border: none; "
                                "border-radius: 6px; "
                                "padding: 8px 16px; "
                                "} "
                                "QPushButton:hover { "
                                "background-color: #7f8c8d; "
                                "} "
                                "QPushButton:pressed { "
                                "background-color: #626567; "
                                "}");

    buttonLayout->addStretch();
    buttonLayout->addWidget(cancelButton);
    buttonLayout->addSpacing(10);
    buttonLayout->addWidget(acceptButton);

    mainLayout->addLayout(buttonLayout);
}

void ImageCropDialog::setupControlPanel()
{
    controlGroupBox = new QGroupBox("裁剪设置", this);
    controlLayout = new QVBoxLayout(controlGroupBox);

    // 裁剪尺寸控制
    sizeLabel = new QLabel("裁剪尺寸:", controlGroupBox);
    sizeLabel->setStyleSheet("QLabel { font-size: 14px; font-weight: bold; }");

    cropSizeSpinBox = new QSpinBox(controlGroupBox);
    cropSizeSpinBox->setRange(200, 1200);
    cropSizeSpinBox->setValue(cropSize);
    cropSizeSpinBox->setSuffix(" px");
    cropSizeSpinBox->setStyleSheet("QSpinBox { font-size: 12px; padding: 4px; }");

    cropSizeSlider = new QSlider(Qt::Horizontal, controlGroupBox);
    cropSizeSlider->setRange(200, 1200);
    cropSizeSlider->setValue(cropSize);

    // 重置按钮
    resetButton = new QPushButton("重置位置", controlGroupBox);
    resetButton->setStyleSheet("QPushButton { "
                               "font-size: 12px; "
                               "background-color: #3498db; "
                               "color: white; "
                               "border: none; "
                               "border-radius: 4px; "
                               "padding: 6px 12px; "
                               "} "
                               "QPushButton:hover { "
                               "background-color: #2980b9; "
                               "}");

    // 预览标签
    previewLabel = new QLabel("预览:", controlGroupBox);
    previewLabel->setStyleSheet("QLabel { font-size: 14px; font-weight: bold; margin-top: 20px; }");

    // 添加到布局
    controlLayout->addWidget(sizeLabel);
    controlLayout->addWidget(cropSizeSpinBox);
    controlLayout->addWidget(cropSizeSlider);
    controlLayout->addSpacing(10);
    controlLayout->addWidget(resetButton);
    controlLayout->addWidget(previewLabel);
    controlLayout->addStretch();

    // 设置样式
    controlGroupBox->setStyleSheet("QGroupBox { "
                                   "font-size: 16px; "
                                   "font-weight: bold; "
                                   "color: #2c3e50; "
                                   "border: 2px solid #bdc3c7; "
                                   "border-radius: 8px; "
                                   "margin-top: 10px; "
                                   "padding-top: 15px; "
                                   "} "
                                   "QGroupBox::title { "
                                   "subcontrol-origin: margin; "
                                   "left: 10px; "
                                   "padding: 0 10px 0 10px; "
                                   "}");
}

void ImageCropDialog::setupConnections()
{
    connect(cropSizeSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), this, &ImageCropDialog::onCropSizeChanged);
    connect(cropSizeSlider, &QSlider::valueChanged, this, &ImageCropDialog::onCropSizeChanged);
    connect(resetButton, &QPushButton::clicked, this, &ImageCropDialog::onResetCrop);
    connect(acceptButton, &QPushButton::clicked, this, &ImageCropDialog::onAcceptCrop);
    connect(cancelButton, &QPushButton::clicked, this, &ImageCropDialog::onCancelCrop);
    connect(cropWidget, &ImageCropWidget::cropChanged, this, &ImageCropDialog::updateCropPreview);
}

void ImageCropDialog::onCropSizeChanged()
{
    int newSize = sender() == cropSizeSpinBox ? cropSizeSpinBox->value() : cropSizeSlider->value();

    if (newSize != cropSize) {
        cropSize = newSize;

        // 同步控件
        if (sender() != cropSizeSpinBox) {
            cropSizeSpinBox->setValue(newSize);
        }
        if (sender() != cropSizeSlider) {
            cropSizeSlider->setValue(newSize);
        }

        cropWidget->setCropSize(cropSize);
        updateCropPreview();
    }
}

void ImageCropDialog::onResetCrop()
{
    cropWidget->resetCropPosition();
    updateCropPreview();
}

void ImageCropDialog::onAcceptCrop()
{
    croppedPixmap = cropWidget->getCroppedPixmap();
    if (croppedPixmap.isNull()) {
        QMessageBox::warning(this, "错误", "无法获取裁剪后的图片！");
        return;
    }

    cropAccepted = true;
    accept();
}

void ImageCropDialog::onCancelCrop()
{
    cropAccepted = false;
    reject();
}

void ImageCropDialog::updateCropPreview()
{
    // 这里可以添加预览更新逻辑
    // 暂时留空，因为主要预览在cropWidget中
}

QPixmap ImageCropDialog::getCroppedPixmap() const
{
    return cropAccepted ? croppedPixmap : QPixmap();
}

// ImageCropWidget 实现
ImageCropWidget::ImageCropWidget(QWidget *parent)
    : QLabel(parent)
    , dragging(false)
    , cropSize(500)
    , scaleFactor(1.0)
{
    setMinimumSize(500, 400);
    setAlignment(Qt::AlignCenter);
    setStyleSheet("QLabel { border: 1px solid #bdc3c7; background-color: #ecf0f1; }");
}

void ImageCropWidget::setOriginalPixmap(const QPixmap &pixmap)
{
    originalPixmap = pixmap;

    // 计算缩放比例以适应显示区域
    QSize widgetSize = size();
    QSize pixmapSize = pixmap.size();

    double scaleX = double(widgetSize.width() - 20) / pixmapSize.width();
    double scaleY = double(widgetSize.height() - 20) / pixmapSize.height();
    scaleFactor = qMin(scaleX, scaleY);
    scaleFactor = qMin(scaleFactor, 1.0); // 不放大

    scaledPixmap = pixmap.scaled(pixmapSize * scaleFactor, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    // 居中显示
    setPixmap(scaledPixmap);

    // 初始化裁剪区域
    updateCropRect();
}

void ImageCropWidget::setCropSize(int size)
{
    cropSize = size;
    updateCropRect();
    update();
}

void ImageCropWidget::updateCropRect()
{
    if (scaledPixmap.isNull()) return;

    int scaledCropSize = cropSize * scaleFactor;

    // 计算图片在widget中的位置
    QRect pixmapRect;
    pixmapRect.setSize(scaledPixmap.size());
    pixmapRect.moveCenter(rect().center());

    // 初始化裁剪区域在图片中心
    cropRect.setSize(QSize(scaledCropSize, scaledCropSize));
    cropRect.moveCenter(pixmapRect.center());

    constrainCropRect();
}

void ImageCropWidget::constrainCropRect()
{
    if (scaledPixmap.isNull()) return;

    // 计算图片在widget中的位置
    QRect pixmapRect;
    pixmapRect.setSize(scaledPixmap.size());
    pixmapRect.moveCenter(rect().center());

    // 确保裁剪区域在图片范围内
    if (cropRect.left() < pixmapRect.left()) {
        cropRect.moveLeft(pixmapRect.left());
    }
    if (cropRect.top() < pixmapRect.top()) {
        cropRect.moveTop(pixmapRect.top());
    }
    if (cropRect.right() > pixmapRect.right()) {
        cropRect.moveRight(pixmapRect.right());
    }
    if (cropRect.bottom() > pixmapRect.bottom()) {
        cropRect.moveBottom(pixmapRect.bottom());
    }
}

void ImageCropWidget::resetCropPosition()
{
    updateCropRect();
    update();
    emit cropChanged();
}

QRect ImageCropWidget::getCropRect() const
{
    if (scaledPixmap.isNull()) return QRect();

    // 计算图片在widget中的位置
    QRect pixmapRect;
    pixmapRect.setSize(scaledPixmap.size());
    pixmapRect.moveCenter(rect().center());

    // 将裁剪区域坐标转换为原图坐标
    QRect originalCropRect;
    originalCropRect.setLeft((cropRect.left() - pixmapRect.left()) / scaleFactor);
    originalCropRect.setTop((cropRect.top() - pixmapRect.top()) / scaleFactor);
    originalCropRect.setWidth(cropRect.width() / scaleFactor);
    originalCropRect.setHeight(cropRect.height() / scaleFactor);

    return originalCropRect;
}

QPixmap ImageCropWidget::getCroppedPixmap() const
{
    QRect cropRectInOriginal = getCropRect();
    if (cropRectInOriginal.isValid() && !originalPixmap.isNull()) {
        return originalPixmap.copy(cropRectInOriginal);
    }
    return QPixmap();
}

void ImageCropWidget::paintEvent(QPaintEvent *event)
{
    QLabel::paintEvent(event);

    if (scaledPixmap.isNull()) return;

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // 计算图片在widget中的位置
    QRect pixmapRect;
    pixmapRect.setSize(scaledPixmap.size());
    pixmapRect.moveCenter(rect().center());

    // 绘制半透明遮罩，但跳过裁剪区域
    QRegion maskRegion(rect());
    maskRegion = maskRegion.subtracted(QRegion(cropRect));
    painter.setClipRegion(maskRegion);
    painter.fillRect(rect(), QColor(0, 0, 0, 120));

    // 重置裁剪区域
    painter.setClipping(false);

    // 绘制裁剪框边界 - 使用更明显的颜色和样式
    painter.setPen(QPen(QColor(0, 150, 255), 3, Qt::SolidLine)); // 蓝色边框
    painter.drawRect(cropRect);

    // 绘制内部虚线边框以增强视觉效果
    painter.setPen(QPen(QColor(255, 255, 255), 1, Qt::DashLine));
    QRect innerRect = cropRect.adjusted(2, 2, -2, -2);
    painter.drawRect(innerRect);

    // 绘制角落标记 - 使用更醒目的颜色
    int cornerSize = 15;
    painter.setPen(QPen(QColor(0, 150, 255), 4)); // 蓝色角落标记

    // 左上角
    painter.drawLine(cropRect.topLeft(), cropRect.topLeft() + QPoint(cornerSize, 0));
    painter.drawLine(cropRect.topLeft(), cropRect.topLeft() + QPoint(0, cornerSize));

    // 右上角
    painter.drawLine(cropRect.topRight(), cropRect.topRight() + QPoint(-cornerSize, 0));
    painter.drawLine(cropRect.topRight(), cropRect.topRight() + QPoint(0, cornerSize));

    // 左下角
    painter.drawLine(cropRect.bottomLeft(), cropRect.bottomLeft() + QPoint(cornerSize, 0));
    painter.drawLine(cropRect.bottomLeft(), cropRect.bottomLeft() + QPoint(0, -cornerSize));

    // 右下角
    painter.drawLine(cropRect.bottomRight(), cropRect.bottomRight() + QPoint(-cornerSize, 0));
    painter.drawLine(cropRect.bottomRight(), cropRect.bottomRight() + QPoint(0, -cornerSize));

    // 添加中心十字线帮助对齐
    painter.setPen(QPen(QColor(0, 150, 255), 1, Qt::DashLine));
    QPoint center = cropRect.center();
    int crossSize = 20;
    painter.drawLine(center - QPoint(crossSize, 0), center + QPoint(crossSize, 0));
    painter.drawLine(center - QPoint(0, crossSize), center + QPoint(0, crossSize));
}

void ImageCropWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && cropRect.contains(event->pos())) {
        dragging = true;
        dragStartPos = event->pos() - cropRect.topLeft();
        setCursor(Qt::ClosedHandCursor);
    }
}

void ImageCropWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (dragging) {
        cropRect.moveTopLeft(event->pos() - dragStartPos);
        constrainCropRect();
        update();
        emit cropChanged();
    } else if (cropRect.contains(event->pos())) {
        setCursor(Qt::OpenHandCursor);
    } else {
        setCursor(Qt::ArrowCursor);
    }
}

void ImageCropWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        dragging = false;
        setCursor(Qt::ArrowCursor);
    }
}
