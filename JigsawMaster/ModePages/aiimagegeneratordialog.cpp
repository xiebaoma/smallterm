#include "aiimagegeneratordialog.h"
#include <QDebug>
#include <QFile>
#include <QDateTime>
#include <QTimer>
#include <QPainter>
#include <QEvent>
#include <QMouseEvent>

AIImageGeneratorDialog::AIImageGeneratorDialog(QWidget *parent)
    : QDialog(parent)
    , mainLayout(nullptr)
    , scrollArea(nullptr)
    , contentWidget(nullptr)
    , promptGroupBox(nullptr)
    , promptTextEdit(nullptr)
    , generateButton(nullptr)
    , imageGroupBox(nullptr)
    , imageLayout(nullptr)
    , imageButtonGroup(nullptr)
    , noImagesLabel(nullptr)
    , buttonLayout(nullptr)
    , confirmButton(nullptr)
    , backButton(nullptr)
    , networkManager(nullptr)
    , selectedImageIndex(-1)
    , isGenerating(false)
    , imagesGenerated(0)
    , savedImagePath(QString())
    , isClosing(false)
{
    setWindowTitle("AI图片生成");
    setMinimumSize(900, 700);
    resize(1000, 800);

    networkManager = new QNetworkAccessManager(this);
    imageButtonGroup = new QButtonGroup(this);

    setupUI();
    setupConnections();
    updateUIState();
}

AIImageGeneratorDialog::~AIImageGeneratorDialog()
{
    // 清理网络请求
    for (QNetworkReply *reply : pendingReplies) {
        if (reply) {
            reply->abort();
            reply->deleteLater();
        }
    }
}

void AIImageGeneratorDialog::setupUI()
{
    mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    // 创建滚动区域
    scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    contentWidget = new QWidget();
    QVBoxLayout *contentLayout = new QVBoxLayout(contentWidget);
    contentLayout->setSpacing(15);

    // 提示词输入区域
    promptGroupBox = new QGroupBox("提示词输入", this);
    promptGroupBox->setStyleSheet("QGroupBox { "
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

    QVBoxLayout *promptLayout = new QVBoxLayout(promptGroupBox);
    promptTextEdit = new QTextEdit(promptGroupBox);
    promptTextEdit->setPlaceholderText("请输入图片描述，例如：一只可爱的小猫坐在窗台上，阳光洒在它的身上...");
    promptTextEdit->setMinimumHeight(100);
    promptTextEdit->setStyleSheet("QTextEdit { "
                                  "font-size: 14px; "
                                  "border: 2px solid #bdc3c7; "
                                  "border-radius: 6px; "
                                  "padding: 8px; "
                                  "}");

    generateButton = new QPushButton("生成图片", promptGroupBox);
    generateButton->setMinimumSize(150, 45);
    generateButton->setStyleSheet("QPushButton { "
                                  "font-size: 16px; "
                                  "font-weight: bold; "
                                  "background-color: #3498db; "
                                  "color: white; "
                                  "border: none; "
                                  "border-radius: 6px; "
                                  "padding: 10px 20px; "
                                  "} "
                                  "QPushButton:hover { "
                                  "background-color: #2980b9; "
                                  "} "
                                  "QPushButton:pressed { "
                                  "background-color: #21618c; "
                                  "} "
                                  "QPushButton:disabled { "
                                  "background-color: #95a5a6; "
                                  "}");

    QHBoxLayout *generateButtonLayout = new QHBoxLayout();
    generateButtonLayout->addStretch();
    generateButtonLayout->addWidget(generateButton);
    generateButtonLayout->addStretch();

    promptLayout->addWidget(promptTextEdit);
    promptLayout->addSpacing(10);
    promptLayout->addLayout(generateButtonLayout);

    // 图片显示区域
    imageGroupBox = new QGroupBox("生成的图片", this);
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

    imageLayout = new QHBoxLayout(imageGroupBox);
    imageLayout->setSpacing(20);

    // 初始显示提示信息
    noImagesLabel = new QLabel("请在上方输入提示词并点击生成按钮", imageGroupBox);
    noImagesLabel->setAlignment(Qt::AlignCenter);
    noImagesLabel->setStyleSheet("QLabel { "
                                 "color: #7f8c8d; "
                                 "font-size: 14px; "
                                 "padding: 40px; "
                                 "}");
    imageLayout->addWidget(noImagesLabel);

    contentLayout->addWidget(promptGroupBox);
    contentLayout->addWidget(imageGroupBox);
    contentLayout->addStretch();

    scrollArea->setWidget(contentWidget);
    mainLayout->addWidget(scrollArea);

    // 控制按钮
    buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();

    backButton = new QPushButton("返回", this);
    backButton->setMinimumSize(120, 40);
    backButton->setStyleSheet("QPushButton { "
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
                              "background-color: #6c7a7b; "
                              "}");

    confirmButton = new QPushButton("确认选择", this);
    confirmButton->setMinimumSize(120, 40);
    confirmButton->setStyleSheet("QPushButton { "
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
                                 "} "
                                 "QPushButton:disabled { "
                                 "background-color: #95a5a6; "
                                 "}");

    buttonLayout->addWidget(backButton);
    buttonLayout->addSpacing(15);
    buttonLayout->addWidget(confirmButton);
    buttonLayout->addStretch();

    mainLayout->addLayout(buttonLayout);
    setLayout(mainLayout);
}

void AIImageGeneratorDialog::setupConnections()
{
    connect(generateButton, &QPushButton::clicked, this, &AIImageGeneratorDialog::onGenerateClicked);
    connect(confirmButton, &QPushButton::clicked, this, &AIImageGeneratorDialog::onConfirmClicked);
    connect(backButton, &QPushButton::clicked, this, &AIImageGeneratorDialog::onBackClicked);
    // 不再需要图片选择连接，因为只有一张图片
}

void AIImageGeneratorDialog::onGenerateClicked()
{
    QString prompt = promptTextEdit->toPlainText().trimmed();
    if (prompt.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入图片描述！");
        return;
    }

    currentPrompt = prompt;
    generateImages(prompt);
}

void AIImageGeneratorDialog::generateImages(const QString &prompt)
{
    isGenerating = true;
    imagesGenerated = 0;
    selectedImageIndex = -1;
    generatedImages.clear();
    clearImageSelection();
    updateUIState();

    generateButton->setEnabled(false);
    generateButton->setText("生成中...");

    // ========== GPT-image-1 API 调用代码 ==========
    // 请在此处替换为您的API密钥
    QString apiKey = "sk-nGT7lTobApNMcAvlF5EtQuS1fHrD14sURiw8CisiVXY2hcUn";  // TODO: 请替换为您的实际API密钥
    
    // 如果API密钥未配置，使用占位图片模式
    if (apiKey == "YOUR_API_KEY_HERE" || apiKey.isEmpty()) {
        QMessageBox::warning(this, "API密钥未配置", 
                             "请先在代码中配置GPT-image-1 API密钥。\n\n"
                             "将使用占位图片模式进行演示。");
        
        // 使用占位图片
        QTimer::singleShot(1000, this, [this, prompt]() {
            QVector<QPixmap> placeholders;
            
            // 只生成一张占位图片
            QPixmap placeholder(512, 512);
            placeholder.fill(QColor(220, 240, 255));
            
            QPainter painter(&placeholder);
            painter.setPen(QPen(Qt::black, 2));
            painter.setFont(QFont("Arial", 24, QFont::Bold));
            painter.drawText(placeholder.rect(), Qt::AlignCenter, 
                            QString("生成的图片\n\n提示词:\n%1\n\n(占位模式)").arg(prompt));
            painter.end();
            
            placeholders.append(placeholder);
            
            displayGeneratedImages(placeholders);
            isGenerating = false;
            generateButton->setEnabled(true);
            generateButton->setText("生成图片");
            updateUIState();
        });
        return;
    }

    // GPT-image-1 API 调用
    // API端点
    QUrl apiUrl("https://api.vectorengine.ai/v1/images/generations");
    QNetworkRequest request;
    request.setUrl(apiUrl);
    
    // 设置请求头
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", QString("Bearer %1").arg(apiKey).toUtf8());
    
    // 构建JSON请求体
    // API请求格式示例：
    // {
    //     "size": "1024x1536",
    //     "prompt": "一只可爱的小猪",
    //     "model": "gpt-image-1",
    //     "n": 1
    // }
    QJsonObject json;
    json["model"] = "gpt-image-1";        // 使用GPT-image-1模型
    json["prompt"] = prompt;               // 提示词
    json["n"] = 1;                         // 生成1张图片
    json["size"] = "1024x1024";           // 图片尺寸：可选 "256x256", "512x512", "1024x1024", "1024x1536" 等
    // 注意：根据API文档，可能不需要response_format参数，如果API返回错误，可以尝试添加：
    // json["response_format"] = "url";       // 返回格式：可选 "url" 或 "b64_json"
    
    // 如果API不支持一次生成多张图片，可以改为调用3次（每次n=1）
    // 取消下面的注释，并注释掉上面的单次调用代码
    /*
    // 方式2：如果API只支持一次生成1张，调用3次
    for (int i = 0; i < 3; i++) {
        QJsonObject json;
        json["model"] = "gpt-image-1";
        json["prompt"] = prompt;
        json["n"] = 1;  // 每次只生成1张
        json["size"] = "1024x1024";
        json["response_format"] = "url";
        
        QJsonDocument doc(json);
        QNetworkReply *reply = networkManager->post(request, doc.toJson());
        connect(reply, &QNetworkReply::finished, this, [this, i]() {
            // 在onImageReplyFinished中处理单张图片
            // 需要修改onImageReplyFinished来累积3张图片
        });
        pendingReplies.append(reply);
    }
    return;  // 如果使用方式2，在这里return
    */
    
    // 发送POST请求
    QJsonDocument doc(json);
    QNetworkReply *reply = networkManager->post(request, doc.toJson());
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        onImageReplyFinished(reply);
    });
    pendingReplies.append(reply);
}

void AIImageGeneratorDialog::onImageReplyFinished(QNetworkReply *reply)
{
    // 检查HTTP状态码
    int statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    
    if (reply->error() != QNetworkReply::NoError || statusCode != 200) {
        // 如果对话框正在关闭，不显示错误消息
        if (isClosing) {
            isGenerating = false;
            generateButton->setEnabled(true);
            generateButton->setText("生成图片");
            updateUIState();
            reply->deleteLater();
            pendingReplies.removeAll(reply);
            return;
        }
        
        // 尝试解析API返回的错误信息
        QByteArray errorData = reply->readAll();
        QString errorMessage = reply->errorString();
        
        // 尝试解析JSON错误响应
        QJsonDocument errorDoc = QJsonDocument::fromJson(errorData);
        if (!errorDoc.isNull() && errorDoc.isObject()) {
            QJsonObject errorObj = errorDoc.object();
            if (errorObj.contains("error")) {
                QJsonObject error = errorObj["error"].toObject();
                if (error.contains("message")) {
                    errorMessage = error["message"].toString();
                } else if (error.contains("code")) {
                    errorMessage = QString("错误代码: %1").arg(error["code"].toString());
                }
            }
        }
        
        QString fullErrorMessage = QString("生成图片失败：%1").arg(errorMessage);
        if (statusCode != 0 && statusCode != 200) {
            fullErrorMessage += QString("\nHTTP状态码：%1").arg(statusCode);
        }
        if (reply->error() != QNetworkReply::NoError) {
            fullErrorMessage += QString("\n网络错误代码：%1").arg(reply->error());
        }
        
        QMessageBox::critical(this, "API错误", fullErrorMessage);
        
        isGenerating = false;
        generateButton->setEnabled(true);
        generateButton->setText("生成图片");
        updateUIState();
        reply->deleteLater();
        pendingReplies.removeAll(reply);
        return;
    }

    QByteArray data = reply->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    
    if (doc.isNull() || !doc.isObject()) {
        // 如果对话框正在关闭，不显示错误消息
        if (!isClosing) {
            QMessageBox::critical(this, "错误", "API返回的数据格式不正确");
        }
        isGenerating = false;
        generateButton->setEnabled(true);
        generateButton->setText("生成图片");
        updateUIState();
        reply->deleteLater();
        pendingReplies.removeAll(reply);
        return;
    }
    
    QJsonObject obj = doc.object();

    // 解析GPT-image-1 API响应
    // API响应格式：{"data": [{"url": "https://..."}, {"url": "https://..."}, ...]}
    if (obj.contains("data")) {
        QJsonArray dataArray = obj["data"].toArray();
        
        // 使用成员变量来存储图片，避免lambda捕获局部变量的问题
        generatedImages.clear();
        imagesGenerated = 0;
        
        // 处理每张图片的URL
        for (const QJsonValue &value : dataArray) {
            QJsonObject item = value.toObject();
            
            // 支持两种响应格式：url 或 b64_json
            if (item.contains("url")) {
                // 方式1：返回的是URL，需要下载
                QString imageUrl = item["url"].toString();
                
                // 下载图片
                QUrl url(imageUrl);
                QNetworkRequest imageRequest;
                imageRequest.setUrl(url);
                QNetworkReply *imageReply = networkManager->get(imageRequest);
                pendingReplies.append(imageReply);
                
                connect(imageReply, &QNetworkReply::finished, this, [this, imageReply]() {
                    if (imageReply->error() == QNetworkReply::NoError) {
                        QByteArray imageData = imageReply->readAll();
                        QPixmap pixmap;
                        if (pixmap.loadFromData(imageData)) {
                            generatedImages.append(pixmap);
                            imagesGenerated++;
                            
                            if (imagesGenerated == 1) {
                                displayGeneratedImages(generatedImages);
                                isGenerating = false;
                                generateButton->setEnabled(true);
                                generateButton->setText("生成图片");
                                updateUIState();
                            }
                        } else {
                            // 如果对话框正在关闭，不显示错误消息
                            if (!isClosing) {
                                QMessageBox::warning(this, "警告", "图片数据解析失败");
                            }
                        }
                    } else {
                        // 如果对话框正在关闭，不显示错误消息
                        if (!isClosing) {
                            QMessageBox::warning(this, "警告", 
                                                 QString("下载图片失败：%1").arg(imageReply->errorString()));
                        }
                    }
                    imageReply->deleteLater();
                    pendingReplies.removeAll(imageReply);
                });
            } else if (item.contains("b64_json")) {
                // 方式2：返回的是base64编码的图片数据
                QString base64Data = item["b64_json"].toString();
                QByteArray imageData = QByteArray::fromBase64(base64Data.toUtf8());
                QPixmap pixmap;
                if (pixmap.loadFromData(imageData)) {
                    generatedImages.append(pixmap);
                    imagesGenerated++;
                    
                    if (imagesGenerated == 1) {
                        displayGeneratedImages(generatedImages);
                        isGenerating = false;
                        generateButton->setEnabled(true);
                        generateButton->setText("生成图片");
                        updateUIState();
                    }
                } else {
                    // 如果对话框正在关闭，不显示错误消息
                    if (!isClosing) {
                        QMessageBox::warning(this, "警告", "Base64图片数据解析失败");
                    }
                }
            }
        }
        
        // 如果没有图片数据，显示错误
        if (dataArray.isEmpty()) {
            // 如果对话框正在关闭，不显示错误消息
            if (!isClosing) {
                QMessageBox::warning(this, "警告", "API返回的图片数据为空");
            }
            isGenerating = false;
            generateButton->setEnabled(true);
            generateButton->setText("生成图片");
            updateUIState();
        }
    } else {
        // 如果对话框正在关闭，不显示错误消息
        if (!isClosing) {
            QMessageBox::critical(this, "错误", "API响应中未找到图片数据");
        }
        isGenerating = false;
        generateButton->setEnabled(true);
        generateButton->setText("生成图片");
        updateUIState();
    }

    reply->deleteLater();
    pendingReplies.removeAll(reply);
}

void AIImageGeneratorDialog::displayGeneratedImages(const QVector<QPixmap> &images)
{
    // 清除之前的显示
    clearImageSelection();

    if (images.isEmpty()) {
        return;
    }

    // 移除"无图片"提示（如果存在）
    if (noImagesLabel && noImagesLabel->isVisible()) {
        imageLayout->removeWidget(noImagesLabel);
        noImagesLabel->hide();
    }

    generatedImages = images;
    selectedImageIndex = 0;  // 只有一张图片，自动选中

    // 只显示一张图片，不需要单选按钮
    if (images.size() > 0) {
        QLabel *imageLabel = new QLabel(imageGroupBox);
        QPixmap scaledPixmap = images[0].scaled(400, 400, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        imageLabel->setPixmap(scaledPixmap);
        imageLabel->setAlignment(Qt::AlignCenter);
        imageLabel->setStyleSheet("QLabel { "
                                  "border: 3px solid #27ae60; "
                                  "border-radius: 8px; "
                                  "background-color: #d5f4e6; "
                                  "padding: 10px; "
                                  "}");

        imageLayout->addStretch();
        imageLayout->addWidget(imageLabel);
        imageLayout->addStretch();

        imageLabels.append(imageLabel);
    }

    updateUIState();
}

void AIImageGeneratorDialog::clearImageSelection()
{
    if (!imageLayout) {
        return;
    }

    // 先移除"无图片"提示（如果存在）
    if (noImagesLabel) {
        imageLayout->removeWidget(noImagesLabel);
        noImagesLabel->hide();
    }

    // 清除单选按钮（虽然现在不再使用，但保留清理逻辑）
    for (QRadioButton *radio : imageRadioButtons) {
        imageButtonGroup->removeButton(radio);
        imageLayout->removeWidget(radio);
        radio->deleteLater();
    }
    imageRadioButtons.clear();

    // 清除图片标签
    for (QLabel *label : imageLabels) {
        imageLayout->removeWidget(label);
        label->deleteLater();
    }
    imageLabels.clear();

    // 清除布局中剩余的项（主要是拉伸项）
    // 安全地清除所有剩余的布局项，包括 addStretch() 创建的项
    QLayoutItem *item;
    while ((item = imageLayout->takeAt(0)) != nullptr) {
        // 只删除非 widget 的项（如拉伸项）
        // widget 已经在上面被移除了，这里不应该再有 widget
        if (item->widget()) {
            // 如果意外还有 widget，只移除不删除（可能已经被删除）
            imageLayout->removeWidget(item->widget());
        }
        delete item;
    }

    // 恢复"无图片"提示（如果需要）
    if (noImagesLabel && generatedImages.isEmpty()) {
        imageLayout->addWidget(noImagesLabel);
        noImagesLabel->show();
    }

    selectedImageIndex = -1;
    updateUIState();
}

bool AIImageGeneratorDialog::eventFilter(QObject *obj, QEvent *event)
{
    if (event->type() == QEvent::MouseButtonPress) {
        QLabel *label = qobject_cast<QLabel*>(obj);
        if (label && label->property("imageIndex").isValid()) {
            int index = label->property("imageIndex").toInt();
            if (index >= 0 && index < imageRadioButtons.size()) {
                imageRadioButtons[index]->setChecked(true);
                onImageSelected(index);
            }
        }
    }
    return QDialog::eventFilter(obj, event);
}

void AIImageGeneratorDialog::onImageSelected(int index)
{
    selectedImageIndex = index;
    
    // 更新选中图片的边框样式
    for (int i = 0; i < imageLabels.size(); i++) {
        if (i == index) {
            imageLabels[i]->setStyleSheet("QLabel { "
                                          "border: 3px solid #27ae60; "
                                          "border-radius: 8px; "
                                          "background-color: #d5f4e6; "
                                          "padding: 5px; "
                                          "}");
        } else {
            imageLabels[i]->setStyleSheet("QLabel { "
                                          "border: 3px solid #bdc3c7; "
                                          "border-radius: 8px; "
                                          "background-color: #ecf0f1; "
                                          "padding: 5px; "
                                          "}");
        }
    }
    
    updateUIState();
}

void AIImageGeneratorDialog::onConfirmClicked()
{
    if (generatedImages.isEmpty()) {
        QMessageBox::warning(this, "提示", "没有可用的图片！");
        return;
    }

    // 保存图片（只有一张，索引为0）
    savedImagePath = saveImage(generatedImages[0], 0);
    if (!savedImagePath.isEmpty()) {
        emit imageSelected(savedImagePath);
        accept();
    } else {
        QMessageBox::critical(this, "错误", "保存图片失败！");
    }
}

QString AIImageGeneratorDialog::saveImage(const QPixmap &pixmap, int index)
{
    // 创建保存目录
    QString saveDir = QStandardPaths::writableLocation(QStandardPaths::PicturesLocation) + "/JigsawMaster/AIGenerated";
    QDir dir;
    if (!dir.exists(saveDir)) {
        dir.mkpath(saveDir);
    }

    // 生成文件名（使用时间戳）
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
    QString fileName = QString("%1/ai_image_%2_%3.png").arg(saveDir).arg(timestamp).arg(index + 1);
    
    // 保存图片
    if (pixmap.save(fileName, "PNG")) {
        return fileName;
    }
    
    return QString();
}

void AIImageGeneratorDialog::onBackClicked()
{
    isClosing = true;
    reject();
}

void AIImageGeneratorDialog::closeEvent(QCloseEvent *event)
{
    // 标记对话框正在关闭
    isClosing = true;
    
    // 如果正在生成，取消所有网络请求
    if (isGenerating) {
        for (QNetworkReply *reply : pendingReplies) {
            if (reply) {
                reply->abort();
            }
        }
    }
    
    // 接受关闭事件
    event->accept();
}

QString AIImageGeneratorDialog::getSelectedImagePath() const
{
    return savedImagePath;
}

void AIImageGeneratorDialog::updateUIState()
{
    // 更新确认按钮状态：只要有图片且不在生成中，就可以确认
    confirmButton->setEnabled(!generatedImages.isEmpty() && !isGenerating);
}

