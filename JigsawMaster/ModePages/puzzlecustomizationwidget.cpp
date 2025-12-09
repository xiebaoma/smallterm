#include "puzzlecustomizationwidget.h"
#include "imagecropdialog.h"
#include "aiimagegeneratordialog.h"
#include <QMessageBox>
#include <QApplication>
#include <QStandardPaths>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include "../JigsawPages/jigsaw33.h"
#include "../JigsawPages/jigsaw44.h"
#include "../JigsawPages/jigsaw55.h"
#include "../JigsawPages/jigsawtriangle.h"
#include "../JigsawPages/jigsaw33rotate.h"
PuzzleCustomizationWidget::PuzzleCustomizationWidget(QWidget *parent)
    : QWidget(parent)
    , mainLayout(nullptr)
    , scrollArea(nullptr)
    , contentWidget(nullptr)
    , imageGroupBox(nullptr)
    , imageLabel(nullptr)
    , importButton(nullptr)
    , aiDrawButton(nullptr)
    , imagePathLabel(nullptr)
    , difficultyGroupBox(nullptr)
    , difficultyButtonGroup(nullptr)
    , difficulty3x3(nullptr)
    , difficulty4x4(nullptr)
    , difficulty5x5(nullptr)
    , difficulty6x6(nullptr)
    , difficultyTriangle(nullptr)
    , difficulty3x3Rotate(nullptr)
    , difficultyInfoLabel(nullptr)
    , buttonLayout(nullptr)
    , schemeButtonLayout(nullptr)
    , startPuzzleButton(nullptr)
    , backButton(nullptr)
    , importSchemeButton(nullptr)
    , exportSchemeButton(nullptr)
    , currentDifficulty("3x3")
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
    setupControlButtons();

    // 添加到内容布局
    contentLayout->addWidget(imageGroupBox);
    contentLayout->addWidget(difficultyGroupBox);
    contentLayout->addStretch();

    // 添加滚动区域到主布局
    mainLayout->addWidget(scrollArea);
    mainLayout->addLayout(schemeButtonLayout);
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

    // AI绘图按钮
    aiDrawButton = new QPushButton("AI绘图", imageGroupBox);
    aiDrawButton->setMinimumSize(120, 40);
    aiDrawButton->setVisible(true);
    aiDrawButton->setStyleSheet("QPushButton { "
                                "font-size: 14px; "
                                "background-color: #3498db; "
                                "color: white; "
                                "border: none; "
                                "border-radius: 6px; "
                                "padding: 8px 16px; "
                                "} "
                                "QPushButton:hover { "
                                "background-color: #2980b9; "
                                "} "
                                "QPushButton:pressed { "
                                "background-color: #21618c; "
                                "}");

    // 居中显示按钮
    QHBoxLayout *buttonCenterLayout = new QHBoxLayout();
    buttonCenterLayout->addStretch();
    buttonCenterLayout->addWidget(importButton);
    buttonCenterLayout->addSpacing(15);
    buttonCenterLayout->addWidget(aiDrawButton);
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
    difficultyTriangle = new QRadioButton("🔺 三角形拼图 - 特殊", difficultyGroupBox);
    difficulty3x3Rotate = new QRadioButton("3x3 (旋转版) - 进阶", difficultyGroupBox);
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
    difficultyTriangle->setStyleSheet(radioButtonStyle);
    difficulty3x3Rotate->setStyleSheet(radioButtonStyle);
    //difficulty6x6->setStyleSheet(radioButtonStyle);

    // 添加到按钮组
    difficultyButtonGroup->addButton(difficulty3x3, 0);
    difficultyButtonGroup->addButton(difficulty4x4, 1);
    difficultyButtonGroup->addButton(difficulty5x5, 2);
    difficultyButtonGroup->addButton(difficultyTriangle, 3);
    difficultyButtonGroup->addButton(difficulty3x3Rotate, 4);
    //difficultyButtonGroup->addButton(difficulty6x6, 4);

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
    difficultyLayout->addWidget(difficultyTriangle);
    difficultyLayout->addWidget(difficulty3x3Rotate);
    //difficultyLayout->addWidget(difficulty6x6);
    difficultyLayout->addWidget(difficultyInfoLabel);
}


void PuzzleCustomizationWidget::setupControlButtons()
{
    // 方案管理按钮布局
    schemeButtonLayout = new QHBoxLayout();

    // 导入方案按钮
    importSchemeButton = new QPushButton("📥 导入方案", this);
    importSchemeButton->setMinimumSize(130, 40);
    importSchemeButton->setStyleSheet("QPushButton { "
                                      "font-size: 14px; "
                                      "background-color: #3498db; "
                                      "color: white; "
                                      "border: none; "
                                      "border-radius: 6px; "
                                      "padding: 8px 16px; "
                                      "} "
                                      "QPushButton:hover { "
                                      "background-color: #2980b9; "
                                      "} "
                                      "QPushButton:pressed { "
                                      "background-color: #21618c; "
                                      "}");

    // 导出方案按钮
    exportSchemeButton = new QPushButton("📤 导出方案", this);
    exportSchemeButton->setMinimumSize(130, 40);
    exportSchemeButton->setStyleSheet("QPushButton { "
                                      "font-size: 14px; "
                                      "background-color: #9b59b6; "
                                      "color: white; "
                                      "border: none; "
                                      "border-radius: 6px; "
                                      "padding: 8px 16px; "
                                      "} "
                                      "QPushButton:hover { "
                                      "background-color: #8e44ad; "
                                      "} "
                                      "QPushButton:pressed { "
                                      "background-color: #71368a; "
                                      "}");

    // 方案按钮布局
    schemeButtonLayout->addStretch();
    schemeButtonLayout->addWidget(importSchemeButton);
    schemeButtonLayout->addSpacing(15);
    schemeButtonLayout->addWidget(exportSchemeButton);
    schemeButtonLayout->addStretch();

    // 主要控制按钮布局
    buttonLayout = new QHBoxLayout();

    // 返回按钮
    backButton = new QPushButton("🏠 返回主页", this);
    backButton->setMinimumSize(130, 50);
    backButton->setStyleSheet("QPushButton { "
                              "font-size: 16px; "
                              "background-color: #95a5a6; "
                              "color: white; "
                              "border: none; "
                              "border-radius: 8px; "
                              "padding: 12px 20px; "
                              "} "
                              "QPushButton:hover { "
                              "background-color: #7f8c8d; "
                              "} "
                              "QPushButton:pressed { "
                              "background-color: #626567; "
                              "}");

    // 开始拼图按钮
    startPuzzleButton = new QPushButton("🧩 开始拼图", this);
    startPuzzleButton->setMinimumSize(130, 50);
    startPuzzleButton->setStyleSheet("QPushButton { "
                                     "font-size: 16px; "
                                     "background-color: #e67e22; "
                                     "color: white; "
                                     "border: none; "
                                     "border-radius: 8px; "
                                     "padding: 12px 20px; "
                                     "font-weight: bold; "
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
    connect(aiDrawButton, &QPushButton::clicked, this, &PuzzleCustomizationWidget::onAIDrawClicked);
    connect(backButton, &QPushButton::clicked, this, &PuzzleCustomizationWidget::onBackClicked);
    connect(startPuzzleButton, &QPushButton::clicked, this, &PuzzleCustomizationWidget::onStartPuzzleClicked);
    connect(importSchemeButton, &QPushButton::clicked, this, &PuzzleCustomizationWidget::onImportSchemeClicked);
    connect(exportSchemeButton, &QPushButton::clicked, this, &PuzzleCustomizationWidget::onExportSchemeClicked);

    // 难度选择变化
    connect(difficultyButtonGroup, QOverload<QAbstractButton*>::of(&QButtonGroup::buttonClicked),
            this, [this]() { onDifficultyChanged(); });
}

void PuzzleCustomizationWidget::onImportImageClicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    "选择拼图图片",
                                                    QStandardPaths::writableLocation(QStandardPaths::PicturesLocation),
                                                    "图片文件 (*.png *.jpg *.jpeg *.bmp *.gif)");

    if (!fileName.isEmpty()) {
        // 加载原始图片
        QPixmap originalPixmap(fileName);
        if (originalPixmap.isNull()) {
            QMessageBox::warning(this, "错误", "无法加载选择的图片文件！");
            return;
        }

        // 检查图片是否为正方形
        if (originalPixmap.width() == originalPixmap.height()) {
            // 已经是正方形，直接使用
            updateImageDisplay(fileName);
            startPuzzleButton->setEnabled(true);
        } else {
            // 不是正方形，需要裁剪
            QMessageBox::StandardButton reply = QMessageBox::question(this,
                                                                      "图片裁剪",
                                                                      "检测到您选择的图片不是正方形。\n\n"
                                                                      "拼图游戏需要正方形图片以获得最佳体验。\n"
                                                                      "是否要裁剪图片为正方形？\n\n"
                                                                      "选择\"是\"进入裁剪模式\n"
                                                                      "选择\"否\"直接使用原图（可能影响游戏体验）",
                                                                      QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel,
                                                                      QMessageBox::Yes);

            if (reply == QMessageBox::Yes) {
                // 打开裁剪对话框
                ImageCropDialog cropDialog(originalPixmap, this);
                if (cropDialog.exec() == QDialog::Accepted) {
                    QPixmap croppedPixmap = cropDialog.getCroppedPixmap();
                    if (!croppedPixmap.isNull()) {
                        // 保存裁剪后的图片到临时文件
                        QString tempDir = QStandardPaths::writableLocation(QStandardPaths::TempLocation);
                        QString tempFileName = tempDir + "/cropped_puzzle_image.png";

                        if (croppedPixmap.save(tempFileName, "PNG")) {
                            updateImageDisplay(tempFileName);
                            startPuzzleButton->setEnabled(true);

                            // 显示成功信息
                            QMessageBox::information(this, "裁剪完成",
                                                     QString("图片已成功裁剪为 %1x%1 像素的正方形！")
                                                         .arg(croppedPixmap.width()));
                        } else {
                            QMessageBox::warning(this, "错误", "保存裁剪后的图片失败！");
                        }
                    }
                }
            } else if (reply == QMessageBox::No) {
                // 直接使用原图
                updateImageDisplay(fileName);
                startPuzzleButton->setEnabled(true);

                QMessageBox::information(this, "提示",
                                         "已导入原始图片。\n\n"
                                         "注意：非正方形图片可能会在拼图过程中被拉伸，"
                                         "影响游戏体验。建议使用正方形图片。");
            }
            // Cancel 情况下什么都不做
        }
    }
}

void PuzzleCustomizationWidget::onAIDrawClicked()
{
    AIImageGeneratorDialog dialog(this);
    connect(&dialog, &AIImageGeneratorDialog::imageSelected, this, [this](const QString &path) {
        if (!path.isEmpty()) {
            // 检查图片是否为正方形
            QPixmap originalPixmap(path);
            if (originalPixmap.isNull()) {
                QMessageBox::warning(this, "错误", "无法加载生成的图片！");
                return;
            }

            if (originalPixmap.width() == originalPixmap.height()) {
                // 已经是正方形，直接使用
                updateImageDisplay(path);
                startPuzzleButton->setEnabled(true);
            } else {
                // 不是正方形，需要裁剪
                QMessageBox::StandardButton reply = QMessageBox::question(this,
                                                                          "图片裁剪",
                                                                          "检测到生成的图片不是正方形。\n\n"
                                                                          "拼图游戏需要正方形图片以获得最佳体验。\n"
                                                                          "是否要裁剪图片为正方形？\n\n"
                                                                          "选择\"是\"进入裁剪模式\n"
                                                                          "选择\"否\"直接使用原图（可能影响游戏体验）",
                                                                          QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel,
                                                                          QMessageBox::Yes);

                if (reply == QMessageBox::Yes) {
                    ImageCropDialog cropDialog(originalPixmap, this);
                    if (cropDialog.exec() == QDialog::Accepted) {
                        QPixmap croppedPixmap = cropDialog.getCroppedPixmap();
                        if (!croppedPixmap.isNull()) {
                            QString tempDir = QStandardPaths::writableLocation(QStandardPaths::TempLocation);
                            QString tempFileName = tempDir + "/cropped_ai_image.png";

                            if (croppedPixmap.save(tempFileName, "PNG")) {
                                updateImageDisplay(tempFileName);
                                startPuzzleButton->setEnabled(true);
                                QMessageBox::information(this, "裁剪完成",
                                                         QString("图片已成功裁剪为 %1x%1 像素的正方形！")
                                                             .arg(croppedPixmap.width()));
                            } else {
                                QMessageBox::warning(this, "错误", "保存裁剪后的图片失败！");
                            }
                        }
                    }
                } else if (reply == QMessageBox::No) {
                    updateImageDisplay(path);
                    startPuzzleButton->setEnabled(true);
                }
            }
        }
    });

    dialog.exec();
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
    case 3:
        currentDifficulty = "triangle";
        difficultyText = "三角形";
        infoText = "当前选择: 🔺 三角形拼图 (特殊玩法)";
        break;
    case 4:
        currentDifficulty = "3x3-rotate";
        difficultyText = "3x3-rotate";
        infoText = "当前选择: 3x3 旋转版 (需要旋转对齐)";
        break;
    }

    difficultyInfoLabel->setText(infoText);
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
                      QString("难度: %1\n\n").arg(currentDifficulty) +
                      QString("确定要开始拼图游戏吗？");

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
        else if(currentDifficulty == "triangle"){
            JigsawTriangle* jigsawTriangle = new JigsawTriangle(currentImagePath);
            jigsawTriangle->setAttribute(Qt::WA_DeleteOnClose);
            jigsawTriangle->show();
        }
        else if(currentDifficulty == "3x3-rotate"){
            Jigsaw33Rotate* jigsaw33r = new Jigsaw33Rotate(currentImagePath);
            jigsaw33r->setAttribute(Qt::WA_DeleteOnClose);
            jigsaw33r->show();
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

    // 禁用开始按钮
    startPuzzleButton->setEnabled(false);
}



void PuzzleCustomizationWidget::onImportSchemeClicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    "导入拼图方案",
                                                    QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation),
                                                    "拼图方案文件 (*.jps);;JSON文件 (*.json);;所有文件 (*.*)");

    if (!fileName.isEmpty()) {
        QFile file(fileName);
        if (!file.open(QIODevice::ReadOnly)) {
            QMessageBox::warning(this, "导入失败", "无法打开方案文件！");
            return;
        }

        QByteArray data = file.readAll();
        file.close();

        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (doc.isNull() || !doc.isObject()) {
            QMessageBox::warning(this, "导入失败", "无效的方案文件格式！");
            return;
        }

        QJsonObject scheme = doc.object();

        // 检查必需字段
        if (!scheme.contains("imagePath") || !scheme.contains("difficulty")) {
            QMessageBox::warning(this, "导入失败", "方案文件缺少必需信息！");
            return;
        }

        QString imagePath = scheme["imagePath"].toString();
        QString difficulty = scheme["difficulty"].toString();

        // 检查图片文件是否存在
        if (!QFile::exists(imagePath)) {
            // 尝试在方案文件同目录下查找
            QFileInfo schemeFileInfo(fileName);
            QString relativePath = schemeFileInfo.path() + "/" + QFileInfo(imagePath).fileName();
            if (QFile::exists(relativePath)) {
                imagePath = relativePath;
            } else {
                QMessageBox::StandardButton reply = QMessageBox::question(
                    this,
                    "图片文件未找到",
                    QString("原图片文件未找到: %1\n\n是否要重新选择图片文件？").arg(QFileInfo(imagePath).fileName()),
                    QMessageBox::Yes | QMessageBox::No
                    );

                if (reply == QMessageBox::Yes) {
                    QString newImagePath = QFileDialog::getOpenFileName(
                        this,
                        "选择拼图图片",
                        QStandardPaths::writableLocation(QStandardPaths::PicturesLocation),
                        "图片文件 (*.png *.jpg *.jpeg *.bmp *.gif)"
                        );

                    if (newImagePath.isEmpty()) {
                        return; // 用户取消了选择
                    }
                    imagePath = newImagePath;
                } else {
                    return; // 用户选择不重新选择图片
                }
            }
        }

        // 应用导入的设置
        updateImageDisplay(imagePath);

        // 设置难度
        if (difficulty == "3x3") {
            difficulty3x3->setChecked(true);
        } else if (difficulty == "4x4") {
            difficulty4x4->setChecked(true);
        } else if (difficulty == "5x5") {
            difficulty5x5->setChecked(true);
        } else if (difficulty == "triangle") {
            difficultyTriangle->setChecked(true);
        } else if (difficulty == "3x3-rotate") {
            difficulty3x3Rotate->setChecked(true);
        }

        currentDifficulty = difficulty;
        updateDifficultyInfo();

        QMessageBox::information(this, "导入成功",
                                 QString("拼图方案已成功导入！\n\n"
                                         "图片: %1\n"
                                         "难度: %2")
                                     .arg(QFileInfo(imagePath).fileName())
                                     .arg(difficulty));
        startPuzzleButton->setEnabled(true);
    }
}

void PuzzleCustomizationWidget::onExportSchemeClicked()
{
    if (currentImagePath.isEmpty()) {
        QMessageBox::warning(this, "提示", "请先导入图片并配置拼图设置！");
        return;
    }

    QString defaultFileName = QString("puzzle_scheme_%1_%2.jps")
                                  .arg(currentDifficulty)
                                  .arg(QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss"));

    QString fileName = QFileDialog::getSaveFileName(this,
                                                    "导出拼图方案",
                                                    QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/" + defaultFileName,
                                                    "拼图方案文件 (*.jps);;JSON文件 (*.json)");

    if (!fileName.isEmpty()) {
        // 确保文件扩展名
        QFileInfo fileInfo(fileName);
        if (fileInfo.suffix().isEmpty()) {
            fileName += ".jps";
        }

        // 创建JSON对象
        QJsonObject scheme;
        scheme["imagePath"] = currentImagePath;
        scheme["difficulty"] = currentDifficulty;
        scheme["imageFileName"] = QFileInfo(currentImagePath).fileName();

        // 添加图片信息
        QPixmap pixmap(currentImagePath);
        if (!pixmap.isNull()) {
            scheme["imageWidth"] = pixmap.width();
            scheme["imageHeight"] = pixmap.height();
        }

        // 写入文件
        QFile file(fileName);
        if (!file.open(QIODevice::WriteOnly)) {
            QMessageBox::warning(this, "导出失败", "无法创建方案文件！");
            return;
        }

        QJsonDocument doc(scheme);
        file.write(doc.toJson());
        file.close();

        // 可选：复制图片文件到方案文件同目录（便于移植）
        QMessageBox::StandardButton reply = QMessageBox::question(
            this,
            "导出成功",
            QString("拼图方案已成功导出到:\n%1\n\n是否要将图片文件复制到同一目录以便移植？")
                .arg(QFileInfo(fileName).fileName()),
            QMessageBox::Yes | QMessageBox::No
            );

        if (reply == QMessageBox::Yes) {
            QString targetImagePath = QFileInfo(fileName).path() + "/" + QFileInfo(currentImagePath).fileName();
            if (QFile::copy(currentImagePath, targetImagePath)) {
                QMessageBox::information(this, "复制成功", "图片文件已成功复制！");
            } else {
                QMessageBox::warning(this, "复制失败", "无法复制图片文件，可能是原目录已有重名文件。");
            }
        }

        QMessageBox::information(this, "导出完成",
                                 QString("拼图方案导出成功！\n\n"
                                         "文件: %1\n"
                                         "图片: %2\n"
                                         "难度: %3")
                                     .arg(QFileInfo(fileName).fileName())
                                     .arg(QFileInfo(currentImagePath).fileName())
                                     .arg(currentDifficulty));

    }
}

// 添加辅助函数来更新难度信息显示
void PuzzleCustomizationWidget::updateDifficultyInfo()
{
    QString infoText;
    if (currentDifficulty == "3x3") {
        infoText = "当前选择: 3x3 (适合新手)";
    } else if (currentDifficulty == "4x4") {
        infoText = "当前选择: 4x4 (适合进阶)";
    } else if (currentDifficulty == "5x5") {
        infoText = "当前选择: 5x5 (有挑战性)";
    } else if (currentDifficulty == "triangle") {
        infoText = "当前选择: 🔺 三角形拼图 (特殊玩法)";
    } else if (currentDifficulty == "3x3-rotate") {
        infoText = "当前选择: 3x3 旋转版 (需要旋转对齐)";
    }
    difficultyInfoLabel->setText(infoText);
}
