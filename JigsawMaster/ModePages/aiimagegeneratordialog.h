#ifndef AIIMAGEGENERATORDIALOG_H
#define AIIMAGEGENERATORDIALOG_H

#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QScrollArea>
#include <QGroupBox>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrl>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QPixmap>
#include <QButtonGroup>
#include <QRadioButton>
#include <QProgressDialog>
#include <QMessageBox>
#include <QStandardPaths>
#include <QDir>
#include <QTimer>
#include <QPainter>
#include <QEvent>
#include <QMouseEvent>
#include <QLayoutItem>
#include <QCloseEvent>

class AIImageGeneratorDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AIImageGeneratorDialog(QWidget *parent = nullptr);
    ~AIImageGeneratorDialog();

    // 获取选中的图片路径
    QString getSelectedImagePath() const;

signals:
    void imageSelected(const QString &imagePath);

private slots:
    void onGenerateClicked();
    void onConfirmClicked();
    void onBackClicked();
    void onImageReplyFinished(QNetworkReply *reply);
    void onImageSelected(int index);

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    void setupUI();
    void setupConnections();
    void generateImages(const QString &prompt);
    void displayGeneratedImages(const QVector<QPixmap> &images);
    void clearImageSelection();
    QString saveImage(const QPixmap &pixmap, int index);
    void updateUIState();
    bool eventFilter(QObject *obj, QEvent *event) override;

    // UI组件
    QVBoxLayout *mainLayout;
    QScrollArea *scrollArea;
    QWidget *contentWidget;

    // 提示词输入区域
    QGroupBox *promptGroupBox;
    QTextEdit *promptTextEdit;
    QPushButton *generateButton;

    // 图片显示区域
    QGroupBox *imageGroupBox;
    QHBoxLayout *imageLayout;
    QVector<QLabel*> imageLabels;
    QVector<QRadioButton*> imageRadioButtons;
    QButtonGroup *imageButtonGroup;
    QLabel *noImagesLabel;

    // 控制按钮
    QHBoxLayout *buttonLayout;
    QPushButton *confirmButton;
    QPushButton *backButton;

    // 网络请求
    QNetworkAccessManager *networkManager;
    QVector<QNetworkReply*> pendingReplies;
    QVector<QPixmap> generatedImages;
    int selectedImageIndex;

    // 状态
    bool isGenerating;
    int imagesGenerated;
    QString currentPrompt;
    QString savedImagePath;
    bool isClosing;  // 标记对话框是否正在关闭
};

#endif // AIIMAGEGENERATORDIALOG_H

