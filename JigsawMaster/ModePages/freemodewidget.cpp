#include "freemodewidget.h"
#include "../JigsawPages/jigsaw33.h"
#include "../JigsawPages/jigsaw44.h"
#include "../JigsawPages/jigsaw55.h"
#include "../JigsawPages/jigsaw33rotate.h"
#include "../JigsawPages/jigsawtriangle.h"
#include <QMessageBox>

FreeModeWidget::FreeModeWidget(QWidget *parent)
    : QWidget(parent)
    , mainLayout(nullptr)
    , imageGroupBox(nullptr)
    , imageComboBox(nullptr)
    , imagePreviewLabel(nullptr)
    , difficultyGroupBox(nullptr)
    , difficultyButtonGroup(nullptr)
    , difficulty3x3(nullptr)
    , difficulty4x4(nullptr)
    , difficulty5x5(nullptr)
    , difficulty6x6(nullptr)
    , difficultyTriangle(nullptr)
    , difficultyInfoLabel(nullptr)
    , buttonLayout(nullptr)
    , startPuzzleButton(nullptr)
    , backButton(nullptr)
    , currentImagePath("://images/images/boat.jpg")
    , currentDifficulty("3x3")
{
    setupUI();
    setupConnections();
    initializeImageSelection();
}

FreeModeWidget::~FreeModeWidget()
{
}

void FreeModeWidget::setupUI()
{
    mainLayout = new QVBoxLayout(this);

    setupImageSection();
    setupDifficultySection();
    setupControlButtons();

    mainLayout->addWidget(imageGroupBox);
    mainLayout->addWidget(difficultyGroupBox);
    mainLayout->addStretch();
    mainLayout->addLayout(buttonLayout);

    setLayout(mainLayout);
}

void FreeModeWidget::setupImageSection()
{
    imageGroupBox = new QGroupBox("选择图片", this);
    imageGroupBox->setStyleSheet("QGroupBox { "
                                 "font-size: 16px; font-weight: bold; color: #2c3e50; "
                                 "border: 2px solid #bdc3c7; border-radius: 8px; "
                                 "margin-top: 10px; padding-top: 15px; } "
                                 "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 10px; }");

    QVBoxLayout *imageLayout = new QVBoxLayout(imageGroupBox);

    imageComboBox = new QComboBox(imageGroupBox);
    imageComboBox->addItem("船");
    imageComboBox->addItem("缆车");
    imageComboBox->addItem("海岸");
    imageComboBox->addItem("鹅卵石沙滩");
    imageComboBox->addItem("鹰");
    imageComboBox->addItem("火烈鸟");
    imageComboBox->addItem("男人");
    imageComboBox->setStyleSheet("QComboBox { "
                                 "font-size: 16px; padding: 10px; "
                                 "background-color: #ecf0f1; border: 2px solid #bdc3c7; "
                                 "border-radius: 6px; color: #2c3e50; } "
                                 "QComboBox::drop-down { border: none; } "
                                 "QComboBox QAbstractItemView { "
                                 "background-color: #ecf0f1; selection-background-color: #3498db; }");

    imagePreviewLabel = new QLabel(imageGroupBox);
    imagePreviewLabel->setFixedSize(300, 300);
    imagePreviewLabel->setStyleSheet("QLabel { "
                                     "border: 3px solid #3498db; border-radius: 8px; "
                                     "background-color: #2c3e50; }");
    QPixmap pixmap(currentImagePath);
    if (!pixmap.isNull()) {
        imagePreviewLabel->setPixmap(pixmap.scaled(imagePreviewLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    } else {
        imagePreviewLabel->setText("无法加载图片");
    }

    imageLayout->addWidget(imageComboBox);
    imageLayout->addWidget(imagePreviewLabel);
    imageLayout->addStretch();
}

void FreeModeWidget::setupDifficultySection()
{
    difficultyGroupBox = new QGroupBox("选择难度", this);
    difficultyGroupBox->setStyleSheet("QGroupBox { "
                                      "font-size: 16px; font-weight: bold; color: #2c3e50; "
                                      "border: 2px solid #bdc3c7; border-radius: 8px; "
                                      "margin-top: 10px; padding-top: 15px; } "
                                      "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 10px; }");

    QVBoxLayout *difficultyLayout = new QVBoxLayout(difficultyGroupBox);

    difficultyButtonGroup = new QButtonGroup(this);
    difficulty3x3 = new QRadioButton("3x3 (适合新手)");
    difficulty4x4 = new QRadioButton("4x4 (中等难度)");
    difficulty5x5 = new QRadioButton("5x5 (较高难度)");
    difficulty6x6 = new QRadioButton("3x3旋转拼图");
    difficultyTriangle = new QRadioButton("三角形 (创新模式)");
    difficulty3x3->setChecked(true);
    difficultyButtonGroup->addButton(difficulty3x3, 3);
    difficultyButtonGroup->addButton(difficulty4x4, 4);
    difficultyButtonGroup->addButton(difficulty5x5, 5);
    difficultyButtonGroup->addButton(difficulty6x6, 6);
    difficultyButtonGroup->addButton(difficultyTriangle, 7);
    difficultyInfoLabel = new QLabel("当前选择: 3x3 (适合新手)", difficultyGroupBox);
    difficultyInfoLabel->setStyleSheet("QLabel { color: #7f8c8d; font-size: 12px; }");

    difficultyLayout->addWidget(difficulty3x3);
    difficultyLayout->addWidget(difficulty4x4);
    difficultyLayout->addWidget(difficulty5x5);
    difficultyLayout->addWidget(difficulty6x6);
    difficultyLayout->addWidget(difficultyTriangle);
    difficultyLayout->addWidget(difficultyInfoLabel);
    difficultyLayout->addStretch();
}

void FreeModeWidget::setupControlButtons()
{
    buttonLayout = new QHBoxLayout();

    startPuzzleButton = new QPushButton("开始拼图", this);
    startPuzzleButton->setStyleSheet("QPushButton { "
                                     "font-size: 18px; font-weight: bold; "
                                     "background-color: #1abc9c; color: white; "  // 颜色改为蓝绿色
                                     "border: none; border-radius: 10px; padding: 12px 25px; } "  // 增加圆角和内边距
                                     "QPushButton:hover { "
                                     "background-color: #16a085; } "  // 悬停颜色
                                     "QPushButton:pressed { "
                                     "background-color: #149174; }");

    backButton = new QPushButton("返回", this);
    backButton->setStyleSheet("QPushButton { "
                              "font-size: 18px; font-weight: bold; "
                              "background-color: #e74c3c; color: white; "
                              "border: none; border-radius: 10px; padding: 12px 25px; } "  // 增加圆角和内边距
                              "QPushButton:hover { "
                              "background-color: #c0392b; } "
                              "QPushButton:pressed { "
                              "background-color: #a93226; }");

    buttonLayout->addStretch();
    buttonLayout->addWidget(startPuzzleButton);
    buttonLayout->addWidget(backButton);
    buttonLayout->addStretch();
}

void FreeModeWidget::setupConnections()
{
    connect(imageComboBox, QOverload<int>::of(&QComboBox::activated), this, &FreeModeWidget::onImageSelected);
    connect(difficultyButtonGroup, QOverload<QAbstractButton *>::of(&QButtonGroup::buttonClicked), this, &FreeModeWidget::onDifficultyChanged);
    connect(startPuzzleButton, &QPushButton::clicked, this, &FreeModeWidget::onStartPuzzleClicked);
    connect(backButton, &QPushButton::clicked, this, &FreeModeWidget::onBackClicked);
}

void FreeModeWidget::onImageSelected(int index)
{
    QStringList imagePaths = {
        "://images/images/boat.jpg",
        "://images/images/cable.jpg",
        "://images/images/coastal.jpg",
        "://images/images/cobblestone.jpg",
        "://images/images/eagle.jpg",
        "://images/images/flamingo.jpg",
        "://images/images/man.jpg"
    };
    
    // 添加边界检查，防止数组越界
    if (index < 0 || index >= imagePaths.size()) {
        qDebug() << "图片索引超出范围:" << index << "，有效范围: 0-" << (imagePaths.size() - 1);
        QMessageBox::warning(this, "错误", QString("图片索引超出范围: %1").arg(index));
        return;
    }
    
    currentImagePath = imagePaths[index];
    qDebug() << "选择图片索引:" << index << "，路径:" << currentImagePath;
    
    QPixmap pixmap(currentImagePath);
    if (!pixmap.isNull()) {
        imagePreviewLabel->setPixmap(pixmap.scaled(imagePreviewLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        qDebug() << "图片加载成功:" << currentImagePath;
    } else {
        imagePreviewLabel->setText("无法加载图片");
        qDebug() << "图片加载失败:" << currentImagePath;
        QMessageBox::warning(this, "错误", "无法加载图片: " + currentImagePath);
    }
}

void FreeModeWidget::onDifficultyChanged()
{
    int size = difficultyButtonGroup->checkedId();
    if (size == 7) {
        currentDifficulty = "triangle";
        difficultyInfoLabel->setText("当前选择: 三角形 (创新模式)");
    } else {
        if (size == 6) {
            currentDifficulty = "3x3rotate";
            difficultyInfoLabel->setText("当前选择: 3x3旋转拼图 (旋转挑战)");
        } else {
            currentDifficulty = QString("%1x%1").arg(size);
            difficultyInfoLabel->setText(QString("当前选择: %1 (适合%2)").arg(currentDifficulty).arg(
                size == 3 ? "新手" : size == 4 ? "中等难度" : "较高难度"));
        }
    }
}

void FreeModeWidget::onStartPuzzleClicked()
{
    if (currentImagePath.isEmpty()) {
        QMessageBox::warning(this, "提示", "请先选择一张图片！");
        return;
    }

    // 验证图片路径是否有效
    QPixmap testPixmap(currentImagePath);
    if (testPixmap.isNull()) {
        QMessageBox::warning(this, "错误", "选择的图片无法加载，请重新选择！");
        return;
    }

    QString message = QString("拼图配置:\n\n"
                              "图片: %1\n"
                              "难度: %2\n\n"
                              "确定要开始拼图游戏吗？")
                          .arg(imageComboBox->currentText().split(" - ").first())
                          .arg(currentDifficulty);

    if (QMessageBox::information(this, "开始拼图", message, QMessageBox::Ok | QMessageBox::Cancel) == QMessageBox::Ok) {
        if(currentDifficulty == "3x3"){
            Jigsaw33* jigsaw33 =new Jigsaw33(currentImagePath);
            jigsaw33->setAttribute(Qt::WA_DeleteOnClose);
            jigsaw33->show();
        }
        else if(currentDifficulty == "4x4"){
            Jigsaw44* jigsaw44 =new Jigsaw44(currentImagePath);
            jigsaw44->setAttribute(Qt::WA_DeleteOnClose);
            jigsaw44->show();
        }
        else if(currentDifficulty == "5x5"){
            Jigsaw55* jigsaw55 =new Jigsaw55(currentImagePath);
            jigsaw55->setAttribute(Qt::WA_DeleteOnClose);
            jigsaw55->show();
        }
        else if(currentDifficulty == "3x3rotate"){
            Jigsaw33Rotate* jigsaw33rot =new Jigsaw33Rotate(currentImagePath);
            jigsaw33rot->setAttribute(Qt::WA_DeleteOnClose);
            jigsaw33rot->show();
        }
        else if(currentDifficulty == "triangle"){
            JigsawTriangle* jigsawTriangle = new JigsawTriangle(currentImagePath);
            jigsawTriangle->setAttribute(Qt::WA_DeleteOnClose);
            jigsawTriangle->show();
        }
        else{
            QMessageBox::information(this, "提示", "拼图游戏功能将在后续版本中实现！");
        }
    }
}

void FreeModeWidget::onBackClicked()
{
    emit backToMainRequested();
}

void FreeModeWidget::initializeImageSelection()
{
    // 验证ComboBox和imagePaths数组的同步性
    QStringList imagePaths = {
        "://images/images/boat.jpg",
        "://images/images/cable.jpg",
        "://images/images/coastal.jpg",
        "://images/images/cobblestone.jpg",
        "://images/images/eagle.jpg",
        "://images/images/flamingo.jpg",
        "://images/images/man.jpg"
    };
    
    int comboBoxCount = imageComboBox->count();
    int imagePathsCount = imagePaths.size();
    
    if (comboBoxCount != imagePathsCount) {
        QMessageBox::warning(this, "配置错误", 
            QString("图片配置不匹配！ComboBox有%1个项目，但图片路径有%2个。")
            .arg(comboBoxCount).arg(imagePathsCount));
    }
    
    // 验证所有图片路径是否有效（移除启动时的调试输出）
    for (int i = 0; i < imagePaths.size(); ++i) {
        QPixmap testPixmap(imagePaths[i]);
        Q_UNUSED(testPixmap);
    }
    
    // 初始化显示第一张图片
    onImageSelected(0);
}
