#include "puzzlecustomizationwidget.h"
#include <QMessageBox>
#include <QApplication>
#include <QStandardPaths>
#include "../JigsawPages/jigsaw33.h"
PuzzleCustomizationWidget::PuzzleCustomizationWidget(QWidget *parent)
    : QWidget(parent)
    , mainLayout(nullptr)
    , scrollArea(nullptr)
    , contentWidget(nullptr)
    , imageGroupBox(nullptr)
    , imageLabel(nullptr)
    , importButton(nullptr)
    , imagePathLabel(nullptr)
    , difficultyGroupBox(nullptr)
    , difficultyButtonGroup(nullptr)
    , difficulty3x3(nullptr)
    , difficulty4x4(nullptr)
    , difficulty5x5(nullptr)
    , difficulty6x6(nullptr)
    , difficultyInfoLabel(nullptr)
    , shapeGroupBox(nullptr)
    , shapeComboBox(nullptr)
    , shapePreviewLabel(nullptr)
    , shapeDescriptionLabel(nullptr)
    , buttonLayout(nullptr)
    , startPuzzleButton(nullptr)
    , backButton(nullptr)
    , currentDifficulty("3x3")
    , currentShape("classic")
{
    setupUI();
    setupConnections();
    resetSettings();
}

PuzzleCustomizationWidget::~PuzzleCustomizationWidget()
{
}

void PuzzleCustomizationWidget::setupUI()
{
    mainLayout = new QVBoxLayout(this);

    // 创建滚动区域以支持内容过多时滚动
    scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    contentWidget = new QWidget();
    scrollArea->setWidget(contentWidget);

    QVBoxLayout *contentLayout = new QVBoxLayout(contentWidget);

    // 设置各个区域
    setupImageSection();
    setupDifficultySection();
    setupShapeSection();
    setupControlButtons();

    // 添加到内容布局
    contentLayout->addWidget(imageGroupBox);
    contentLayout->addWidget(difficultyGroupBox);
    contentLayout->addWidget(shapeGroupBox);
    contentLayout->addStretch();

    // 添加滚动区域到主布局
    mainLayout->addWidget(scrollArea);
    mainLayout->addLayout(buttonLayout);

    setLayout(mainLayout);
}

void PuzzleCustomizationWidget::setupImageSection()
{
    imageGroupBox = new QGroupBox("图片导入", this);
    imageGroupBox->setStyleSheet("QGroupBox { "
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

    QVBoxLayout *imageLayout = new QVBoxLayout(imageGroupBox);

    // 图片显示区域
    imageLabel = new QLabel(imageGroupBox);
    imageLabel->setMinimumSize(300, 200);
    imageLabel->setMaximumSize(400, 300);
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setStyleSheet("QLabel { "
                              "border: 2px dashed #bdc3c7; "
                              "border-radius: 8px; "
                              "background-color: #ecf0f1; "
                              "color: #7f8c8d; "
                              "font-size: 14px; "
                              "}");
    imageLabel->setText("点击下方按钮导入图片\n支持格式: JPG, PNG, BMP");

    // 居中显示图片
    QHBoxLayout *imageCenterLayout = new QHBoxLayout();
    imageCenterLayout->addStretch();
    imageCenterLayout->addWidget(imageLabel);
    imageCenterLayout->addStretch();

    // 导入按钮
    importButton = new QPushButton("导入图片", imageGroupBox);
    importButton->setMinimumSize(120, 40);
    importButton->setStyleSheet("QPushButton { "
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

    // 居中显示按钮
    QHBoxLayout *buttonCenterLayout = new QHBoxLayout();
    buttonCenterLayout->addStretch();
    buttonCenterLayout->addWidget(importButton);
    buttonCenterLayout->addStretch();

    // 图片路径显示
    imagePathLabel = new QLabel("未选择图片", imageGroupBox);
    imagePathLabel->setStyleSheet("QLabel { color: #7f8c8d; font-size: 12px; }");
    imagePathLabel->setAlignment(Qt::AlignCenter);
    imagePathLabel->setWordWrap(true);

    imageLayout->addLayout(imageCenterLayout);
    imageLayout->addSpacing(10);
    imageLayout->addLayout(buttonCenterLayout);
    imageLayout->addSpacing(5);
    imageLayout->addWidget(imagePathLabel);
}

void PuzzleCustomizationWidget::setupDifficultySection()
{
    difficultyGroupBox = new QGroupBox("拼图难度", this);
    difficultyGroupBox->setStyleSheet("QGroupBox { "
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

    QVBoxLayout *difficultyLayout = new QVBoxLayout(difficultyGroupBox);

    // 创建单选按钮组
    difficultyButtonGroup = new QButtonGroup(this);

    // 创建单选按钮
    difficulty3x3 = new QRadioButton("3x3 (9块) - 简单", difficultyGroupBox);
    difficulty4x4 = new QRadioButton("4x4 (16块) - 中等", difficultyGroupBox);
    difficulty5x5 = new QRadioButton("5x5 (25块) - 困难", difficultyGroupBox);
    //difficulty6x6 = new QRadioButton("6x6 (36块) - 专家", difficultyGroupBox);

    // 设置单选按钮样式
    QString radioButtonStyle = "QRadioButton { "
                               "font-size: 14px; "
                               "color: #2c3e50; "
                               "spacing: 8px; "
                               "} "
                               "QRadioButton::indicator { "
                               "width: 18px; "
                               "height: 18px; "
                               "} "
                               "QRadioButton::indicator:unchecked { "
                               "border: 2px solid #bdc3c7; "
                               "border-radius: 9px; "
                               "background-color: white; "
                               "} "
                               "QRadioButton::indicator:checked { "
                               "border: 2px solid #3498db; "
                               "border-radius: 9px; "
                               "background-color: #3498db; "
                               "}";

    difficulty3x3->setStyleSheet(radioButtonStyle);
    difficulty4x4->setStyleSheet(radioButtonStyle);
    difficulty5x5->setStyleSheet(radioButtonStyle);
    //difficulty6x6->setStyleSheet(radioButtonStyle);

    // 添加到按钮组
    difficultyButtonGroup->addButton(difficulty3x3, 0);
    difficultyButtonGroup->addButton(difficulty4x4, 1);
    difficultyButtonGroup->addButton(difficulty5x5, 2);
    //difficultyButtonGroup->addButton(difficulty6x6, 3);

    // 默认选择3x3
    difficulty3x3->setChecked(true);

    // 难度信息标签
    difficultyInfoLabel = new QLabel("当前选择: 3x3 (适合新手)", difficultyGroupBox);
    difficultyInfoLabel->setStyleSheet("QLabel { "
                                       "color: #27ae60; "
                                       "font-size: 13px; "
                                       "font-weight: bold; "
                                       "margin-top: 10px; "
                                       "}");

    difficultyLayout->addWidget(difficulty3x3);
    difficultyLayout->addWidget(difficulty4x4);
    difficultyLayout->addWidget(difficulty5x5);
    //difficultyLayout->addWidget(difficulty6x6);
    difficultyLayout->addWidget(difficultyInfoLabel);
}

void PuzzleCustomizationWidget::setupShapeSection()
{
    shapeGroupBox = new QGroupBox("切割形状", this);
    shapeGroupBox->setStyleSheet("QGroupBox { "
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

    QVBoxLayout *shapeLayout = new QVBoxLayout(shapeGroupBox);

    // 形状选择下拉框
    shapeComboBox = new QComboBox(shapeGroupBox);
    shapeComboBox->addItem("经典拼图 - 传统拼图形状", "classic");
    shapeComboBox->addItem("三角形拼图 - 对角线切割", "triangle");
    // shapeComboBox->addItem("圆形切割 - 圆形碎片", "circle");
    // shapeComboBox->addItem("六边形 - 蜂巢形状", "hexagon");

    shapeComboBox->setStyleSheet("QComboBox { "
                                 "font-size: 14px; "
                                 "padding: 8px; "
                                 "border: 2px solid #bdc3c7; "
                                 "border-radius: 6px; "
                                 "background-color: white; "
                                 "} "
                                 "QComboBox:hover { "
                                 "border-color: #3498db; "
                                 "} "
                                 "QComboBox::drop-down { "
                                 "width: 30px; "
                                 "border: none; "
                                 "} "
                                 "QComboBox::down-arrow { "
                                 "image: none; "
                                 "border: 2px solid #3498db; "
                                 "width: 8px; "
                                 "height: 8px; "
                                 "margin: 4px; "
                                 "}");

    // 形状预览(占位)
    shapePreviewLabel = new QLabel(shapeGroupBox);
    shapePreviewLabel->setMinimumSize(200, 100);
    shapePreviewLabel->setAlignment(Qt::AlignCenter);
    shapePreviewLabel->setStyleSheet("QLabel { "
                                     "border: 2px solid #bdc3c7; "
                                     "border-radius: 6px; "
                                     "background-color: #ecf0f1; "
                                     "color: #7f8c8d; "
                                     "font-size: 12px; "
                                     "}");
    shapePreviewLabel->setText("形状预览区域\n(待实现)");

    // 形状描述
    shapeDescriptionLabel = new QLabel("经典拼图形状，方形拼图。", shapeGroupBox);
    shapeDescriptionLabel->setStyleSheet("QLabel { "
                                         "color: #7f8c8d; "
                                         "font-size: 13px; "
                                         "margin-top: 10px; "
                                         "}");
    shapeDescriptionLabel->setWordWrap(true);

    shapeLayout->addWidget(shapeComboBox);
    shapeLayout->addSpacing(10);

    QHBoxLayout *previewLayout = new QHBoxLayout();
    previewLayout->addStretch();
    previewLayout->addWidget(shapePreviewLabel);
    previewLayout->addStretch();

    shapeLayout->addLayout(previewLayout);
    shapeLayout->addWidget(shapeDescriptionLabel);
}

void PuzzleCustomizationWidget::setupControlButtons()
{
    buttonLayout = new QHBoxLayout();

    // 返回按钮
    backButton = new QPushButton("返回主页", this);
    backButton->setMinimumSize(120, 45);
    backButton->setStyleSheet("QPushButton { "
                              "font-size: 16px; "
                              "background-color: #95a5a6; "
                              "color: white; "
                              "border: none; "
                              "border-radius: 8px; "
                              "padding: 10px 20px; "
                              "} "
                              "QPushButton:hover { "
                              "background-color: #7f8c8d; "
                              "} "
                              "QPushButton:pressed { "
                              "background-color: #626567; "
                              "}");

    // 开始拼图按钮
    startPuzzleButton = new QPushButton("开始拼图", this);
    startPuzzleButton->setMinimumSize(120, 45);
    startPuzzleButton->setStyleSheet("QPushButton { "
                                     "font-size: 16px; "
                                     "background-color: #e67e22; "
                                     "color: white; "
                                     "border: none; "
                                     "border-radius: 8px; "
                                     "padding: 10px 20px; "
                                     "} "
                                     "QPushButton:hover { "
                                     "background-color: #d35400; "
                                     "} "
                                     "QPushButton:pressed { "
                                     "background-color: #ba4a00; "
                                     "} "
                                     "QPushButton:disabled { "
                                     "background-color: #bdc3c7; "
                                     "color: #7f8c8d; "
                                     "}");

    // 初始状态禁用开始按钮
    startPuzzleButton->setEnabled(false);

    buttonLayout->addWidget(backButton);
    buttonLayout->addStretch();
    buttonLayout->addWidget(startPuzzleButton);
}

void PuzzleCustomizationWidget::setupConnections()
{
    // 连接信号和槽
    connect(importButton, &QPushButton::clicked, this, &PuzzleCustomizationWidget::onImportImageClicked);
    connect(backButton, &QPushButton::clicked, this, &PuzzleCustomizationWidget::onBackClicked);
    connect(startPuzzleButton, &QPushButton::clicked, this, &PuzzleCustomizationWidget::onStartPuzzleClicked);

    // 难度选择变化
    connect(difficultyButtonGroup, QOverload<QAbstractButton*>::of(&QButtonGroup::buttonClicked),
            this, [this]() { onDifficultyChanged(); });

    // 形状选择变化
    connect(shapeComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &PuzzleCustomizationWidget::onShapeChanged);
}

void PuzzleCustomizationWidget::onImportImageClicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    "选择拼图图片",
                                                    QStandardPaths::writableLocation(QStandardPaths::PicturesLocation),
                                                    "图片文件 (*.png *.jpg *.jpeg *.bmp *.gif)");

    if (!fileName.isEmpty()) {
        updateImageDisplay(fileName);
        startPuzzleButton->setEnabled(true);
    }
}

void PuzzleCustomizationWidget::onDifficultyChanged()
{
    int selectedId = difficultyButtonGroup->checkedId();
    QString difficultyText;
    QString infoText;

    switch (selectedId) {
    case 0:
        currentDifficulty = "3x3";
        difficultyText = "3x3";
        infoText = "当前选择: 3x3 (适合新手)";
        break;
    case 1:
        currentDifficulty = "4x4";
        difficultyText = "4x4";
        infoText = "当前选择: 4x4 (适合进阶)";
        break;
    case 2:
        currentDifficulty = "5x5";
        difficultyText = "5x5";
        infoText = "当前选择: 5x5 (有挑战性)";
        break;
    // case 3:
    //     currentDifficulty = "6x6";
    //     difficultyText = "6x6";
    //     infoText = "当前选择: 6x6 (专家级别)";
    //     break;
    }

    difficultyInfoLabel->setText(infoText);
}

void PuzzleCustomizationWidget::onShapeChanged()
{
    int index = shapeComboBox->currentIndex();
    currentShape = shapeComboBox->itemData(index).toString();

    QString description;
    switch (index) {
    case 0:
        description = "经典拼图形状，方形拼图。";
        break;
    case 1:
        description = "简单的三角形切割。";
        break;
    // case 2:
    //     description = "圆形切割，具有独特的视觉效果和中等难度。";
    //     break;
    // case 3:
    //     description = "六边形蜂巢形状，提供独特的拼图体验。";
    //     break;
    }

    shapeDescriptionLabel->setText(description);
}

void PuzzleCustomizationWidget::onStartPuzzleClicked()
{
    if (currentImagePath.isEmpty()) {
        QMessageBox::warning(this, "提示", "请先导入一张图片！");
        return;
    }

    // 显示配置确认信息
    QString message = QString("拼图配置:\n\n") +
                      QString("图片: %1\n").arg(QFileInfo(currentImagePath).fileName()) +
                      QString("难度: %1\n").arg(currentDifficulty) +
                      QString("形状: %1\n\n").arg(shapeComboBox->currentText().split(" - ").first()) +
                      QString("确定要开始拼图游戏吗？\n\n(注意: 拼图游戏功能暂未实现)");

    QMessageBox::StandardButton reply = QMessageBox::information(this,
                                                                 "开始拼图",
                                                                 message,
                                                                 QMessageBox::Ok | QMessageBox::Cancel,
                                                                 QMessageBox::Ok);

    //拼图游戏跳转区域
    if (reply == QMessageBox::Ok) {
        if(currentDifficulty == "3x3"){
            Jigsaw33* jigsaw33 =new Jigsaw33(currentImagePath);
            jigsaw33->setAttribute(Qt::WA_DeleteOnClose);
            jigsaw33->show();
        }
        else{
            QMessageBox::information(this, "提示", "拼图游戏功能将在后续版本中实现！");
        }
    }
}

void PuzzleCustomizationWidget::onBackClicked()
{
    // 发送返回主页的信号
    emit backToMainRequested();

    // 可以选择是否重置设置
    // resetSettings();
}

void PuzzleCustomizationWidget::updateImageDisplay(const QString &imagePath)
{
    currentImagePath = imagePath;

    // 加载并缩放图片
    QPixmap pixmap(imagePath);
    if (!pixmap.isNull()) {
        QPixmap scaledPixmap = pixmap.scaled(imageLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
        imageLabel->setPixmap(scaledPixmap);

        // 更新路径标签
        QFileInfo fileInfo(imagePath);
        imagePathLabel->setText(QString("已选择: %1").arg(fileInfo.fileName()));
        imagePathLabel->setStyleSheet("QLabel { color: #27ae60; font-size: 12px; font-weight: bold; }");
    } else {
        QMessageBox::warning(this, "错误", "无法加载选择的图片文件！");
    }
}

void PuzzleCustomizationWidget::resetSettings()
{
    // 重置图片
    currentImagePath.clear();
    imageLabel->clear();
    imageLabel->setText("点击下方按钮导入图片\n支持格式: JPG, PNG, BMP");
    imagePathLabel->setText("未选择图片");
    imagePathLabel->setStyleSheet("QLabel { color: #7f8c8d; font-size: 12px; }");

    // 重置难度选择
    difficulty3x3->setChecked(true);
    currentDifficulty = "3x3";
    difficultyInfoLabel->setText("当前选择: 3x3 (适合新手)");

    // 重置形状选择
    shapeComboBox->setCurrentIndex(0);
    currentShape = "classic";
    shapeDescriptionLabel->setText("经典拼图形状，具有凸起和凹陷的边缘，增加拼图挑战性。");

    // 禁用开始按钮
    startPuzzleButton->setEnabled(false);


}
