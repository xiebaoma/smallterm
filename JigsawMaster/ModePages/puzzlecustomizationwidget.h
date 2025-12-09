#ifndef PUZZLECUSTOMIZATIONWIDGET_H
#define PUZZLECUSTOMIZATIONWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QButtonGroup>
#include <QRadioButton>
#include <QGroupBox>
#include <QFileDialog>
#include <QPixmap>
#include <QScrollArea>

class ImageCropDialog;
class AIImageGeneratorDialog;

class PuzzleCustomizationWidget : public QWidget
{
    Q_OBJECT

public:
    explicit PuzzleCustomizationWidget(QWidget *parent = nullptr);
    ~PuzzleCustomizationWidget();

signals:
    void backToMainRequested();

private slots:
    void onImportImageClicked();
    void onAIDrawClicked();
    void onDifficultyChanged();
    void onStartPuzzleClicked();
    void onBackClicked();
    void onImportSchemeClicked();
    void onExportSchemeClicked();

private:
    void setupUI();
    void setupImageSection();
    void setupDifficultySection();
    void setupControlButtons();
    void setupConnections();
    void updateImageDisplay(const QString &imagePath);
    void resetSettings();
    void updateDifficultyInfo();

    // 主布局组件
    QVBoxLayout *mainLayout;
    QScrollArea *scrollArea;
    QWidget *contentWidget;

    // 图片导入区域
    QGroupBox *imageGroupBox;
    QLabel *imageLabel;
    QPushButton *importButton;
    QPushButton *aiDrawButton;
    QLabel *imagePathLabel;
    QString currentImagePath;

    // 难度选择区域
    QGroupBox *difficultyGroupBox;
    QButtonGroup *difficultyButtonGroup;
    QRadioButton *difficulty3x3;
    QRadioButton *difficulty4x4;
    QRadioButton *difficulty5x5;
    QRadioButton *difficulty6x6;
    QRadioButton *difficultyTriangle;
    QRadioButton *difficulty3x3Rotate;
    QLabel *difficultyInfoLabel;

    // 控制按钮
    QHBoxLayout *buttonLayout;
    QHBoxLayout *schemeButtonLayout;
    QPushButton *startPuzzleButton;
    QPushButton *backButton;
    QPushButton *importSchemeButton;
    QPushButton *exportSchemeButton;

    // 当前设置
    QString currentDifficulty;
};

#endif // PUZZLECUSTOMIZATIONWIDGET_H

