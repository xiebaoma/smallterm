#ifndef IMAGECROPDIALOG_H
#define IMAGECROPDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPixmap>
#include <QMouseEvent>
#include <QPaintEvent>
#include <QPainter>
#include <QRect>
#include <QScrollArea>
#include <QSlider>
#include <QSpinBox>
#include <QGroupBox>

class ImageCropWidget;

class ImageCropDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ImageCropDialog(const QPixmap &originalPixmap, QWidget *parent = nullptr);
    ~ImageCropDialog();

    QPixmap getCroppedPixmap() const;

private slots:
    void onCropSizeChanged();
    void onResetCrop();
    void onAcceptCrop();
    void onCancelCrop();

private:
    void setupUI();
    void setupControlPanel();
    void setupConnections();
    void updateCropPreview();

    QPixmap originalPixmap;
    QPixmap croppedPixmap;

    // UI组件
    QVBoxLayout *mainLayout;
    QHBoxLayout *contentLayout;
    QVBoxLayout *controlLayout;

    // 裁剪区域
    ImageCropWidget *cropWidget;
    QScrollArea *scrollArea;

    // 控制面板
    QGroupBox *controlGroupBox;
    QLabel *sizeLabel;
    QSpinBox *cropSizeSpinBox;
    QSlider *cropSizeSlider;
    QPushButton *resetButton;
    QLabel *previewLabel;

    // 按钮
    QHBoxLayout *buttonLayout;
    QPushButton *acceptButton;
    QPushButton *cancelButton;

    int cropSize;
    bool cropAccepted;
};

// 自定义裁剪组件
class ImageCropWidget : public QLabel
{
    Q_OBJECT

public:
    explicit ImageCropWidget(QWidget *parent = nullptr);

    void setOriginalPixmap(const QPixmap &pixmap);
    void setCropSize(int size);
    QRect getCropRect() const;
    QPixmap getCroppedPixmap() const;
    void resetCropPosition();

signals:
    void cropChanged();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    void updateCropRect();
    void constrainCropRect();

    QPixmap originalPixmap;
    QPixmap scaledPixmap;
    QRect cropRect;
    QPoint dragStartPos;
    bool dragging;
    int cropSize;
    double scaleFactor;
};

#endif // IMAGECROPDIALOG_H
