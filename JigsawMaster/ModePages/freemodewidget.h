#ifndef FREEMODEWIDGET_H
#define FREEMODEWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QButtonGroup>
#include <QRadioButton>

class FreeModeWidget : public QWidget
{
    Q_OBJECT

public:
    explicit FreeModeWidget(QWidget *parent = nullptr);
    ~FreeModeWidget();

signals:
    void backToMainRequested();

private slots:
    void onImageSelected(int index);
    void onDifficultyChanged();
    void onStartPuzzleClicked();
    void onBackClicked();

private:
    void setupUI();
    void setupImageSection();
    void setupDifficultySection();
    void setupControlButtons();
    void setupConnections();

    QVBoxLayout *mainLayout;
    QGroupBox *imageGroupBox;
    QComboBox *imageComboBox;
    QLabel *imagePreviewLabel;
    QGroupBox *difficultyGroupBox;
    QButtonGroup *difficultyButtonGroup;
    QRadioButton *difficulty3x3;
    QRadioButton *difficulty4x4;
    QRadioButton *difficulty5x5;
    QRadioButton *difficulty6x6;
<<<<<<< HEAD
    QRadioButton *difficultyTriangle;
=======
>>>>>>> localdatabase
    QLabel *difficultyInfoLabel;
    QHBoxLayout *buttonLayout;
    QPushButton *startPuzzleButton;
    QPushButton *backButton;

    QString currentImagePath;
    QString currentDifficulty;
};

#endif // FREEMODEWIDGET_H
