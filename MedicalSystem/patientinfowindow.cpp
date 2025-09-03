#include "doctormainwindow.h"
#include "sendandreceive.h"
#include <QJsonObject>
#include <QJsonDocument>

PatientInfoWindow::PatientInfoWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("患者信息");
    resize(450, 650);
    setStyleSheet(
        "QMainWindow {"
        "    background-color: #f0f4f8;"
        "    font-family: 'Segoe UI', Arial, sans-serif;"
        "}"
        "QLabel {"
        "    font-size: 14px;"
        "    color: #2c3e50;"
        "    font-weight: 500;"
        "    padding: 6px;"
        "}"
        "QWidget#infoWidget {"
        "    background-color: #ffffff;"
        "    border: 1px solid #d1d9e6;"
        "    border-radius: 8px;"
        "}"
        "QTableWidget {"
        "    background-color: #ffffff;"
        "    border: 1px solid #d1d9e6;"
        "    border-radius: 8px;"
        "    font-size: 13px;"
        "}"
        "QTableWidget::item {"
        "    padding: 8px;"
        "}"
        "QTableWidget::item:selected {"
        "    background-color: #3498db;"
        "    color: white;"
        "}"
        "QLineEdit {"
        "    padding: 8px;"
        "    font-size: 14px;"
        "    border: 1px solid #d1d9e6;"
        "    border-radius: 6px;"
        "    background-color: #ffffff;"
        "}"
        "QLineEdit:focus {"
        "    border: 1px solid #3498db;"
        "    background-color: #f8fcff;"
        "}"
        "QPushButton {"
        "    background-color: #3498db;"
        "    color: white;"
        "    font-size: 14px;"
        "    font-weight: bold;"
        "    padding: 10px 20px;"
        "    border: none;"
        "    border-radius: 6px;"
        "    min-width: 100px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #2980b9;"
        "}"
        "QPushButton:pressed {"
        "    background-color: #20638f;"
        "}"
        "QPushButton#returnButton {"
        "    background-color: #7f8c8d;"
        "}"
        "QPushButton#returnButton:hover {"
        "    background-color: #6d7676;"
        "}"
        "QPushButton#returnButton:pressed {"
        "    background-color: #596060;"
        "}"
        );

    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(centralWidget);
    layout->setContentsMargins(15, 15, 15, 15); // Reduced margins for compactness
    layout->setSpacing(10); // Tighter spacing

    // Search bar
    QHBoxLayout *searchLayout = new QHBoxLayout();
    searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("输入患者信息");
    searchButton = new QPushButton("搜索");
    searchLayout->addWidget(searchEdit);
    searchLayout->addWidget(searchButton);

    // Patient info section
    patientInfoWidget = new QWidget();
    patientInfoWidget->setObjectName("infoWidget");
    QGridLayout *infoLayout = new QGridLayout(patientInfoWidget);
    infoLayout->setContentsMargins(10, 10, 10, 10);
    infoLayout->setSpacing(8);

    nameLabel = new QLabel("未查询");
    phoneLabel = new QLabel("未查询");
    birthDateLabel = new QLabel("未查询");
    idCardLabel = new QLabel("未查询");
    emailLabel = new QLabel("未查询");

    infoLayout->addWidget(new QLabel("姓名:"), 0, 0);
    infoLayout->addWidget(nameLabel, 0, 1);
    infoLayout->addWidget(new QLabel("电话:"), 1, 0);
    infoLayout->addWidget(phoneLabel, 1, 1);
    infoLayout->addWidget(new QLabel("出生日期:"), 2, 0);
    infoLayout->addWidget(birthDateLabel, 2, 1);
    infoLayout->addWidget(new QLabel("身份证号:"), 3, 0);
    infoLayout->addWidget(idCardLabel, 3, 1);
    infoLayout->addWidget(new QLabel("邮箱:"), 4, 0);
    infoLayout->addWidget(emailLabel, 4, 1);

    // Medical record and prescription section
    QWidget *recordWidget = new QWidget();
    recordWidget->setObjectName("infoWidget");
    QVBoxLayout *recordLayout = new QVBoxLayout(recordWidget);
    recordLayout->setContentsMargins(10, 10, 10, 10);
    recordLayout->setSpacing(8);

    medicalRecordLabel = new QLabel("病例记录: 未查询");
    prescriptionLabel = new QLabel("医嘱: 未查询");
    medicalRecordLabel->setWordWrap(true);
    prescriptionLabel->setWordWrap(true);

    recordLayout->addWidget(new QLabel("病例记录:"));
    recordLayout->addWidget(medicalRecordLabel);
    recordLayout->addWidget(new QLabel("医嘱:"));
    recordLayout->addWidget(prescriptionLabel);

    patientTable = new QTableWidget();
    patientTable->setStyleSheet(
        "QTableWidget {"
        "    gridline-color: #ecf0f1;"
        "}"
        "QHeaderView::section {"
        "    background-color: #3498db;"
        "    color: white;"
        "    padding: 6px;"
        "    border: none;"
        "    font-weight: bold;"
        "}"
        );

    endVisitButton = new QPushButton("结束");
    endVisitButton->setObjectName("returnButton");

    layout->addLayout(searchLayout);
    layout->addWidget(patientInfoWidget);
    layout->addWidget(recordWidget);
    layout->addWidget(patientTable);
    layout->addWidget(endVisitButton);
    layout->addStretch();

    QGraphicsDropShadowEffect *shadowEffect = new QGraphicsDropShadowEffect();
    shadowEffect->setBlurRadius(12);
    shadowEffect->setOffset(0, 3);
    shadowEffect->setColor(QColor(0, 0, 0, 60));
    centralWidget->setGraphicsEffect(shadowEffect);

    setCentralWidget(centralWidget);

    connect(searchButton, &QPushButton::clicked, this, &PatientInfoWindow::onSearchClicked);
    connect(endVisitButton, &QPushButton::clicked, this, &PatientInfoWindow::onEndVisitClicked);

    tcpSocket = new QTcpSocket(this);
    connect(tcpSocket, &QTcpSocket::connected, this, &PatientInfoWindow::onSocketConnected);
    connect(tcpSocket, &QTcpSocket::disconnected, this, &PatientInfoWindow::onSocketDisconnected);
    connect(tcpSocket, &QTcpSocket::errorOccurred, this, &PatientInfoWindow::onSocketError);
}

void PatientInfoWindow::onEndVisitClicked()
{
    parentWidget()->show();
    this->hide();
}

void PatientInfoWindow::onSearchClicked()
{
    QMap<QString, QVariant> variantMap;

    QString patientName = searchEdit->text();

    // 验证空输入
    if (patientName.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "患者名字为空");
        return;
    }

    // 将医生输入数据组织成 QMap
    variantMap["query_patient_info"] = true;
    variantMap["patient_name"] = patientName;

    // 将 QMap 转换为 JSON 格式的 QByteArray
    QJsonObject jsonObject = QJsonObject::fromVariantMap(variantMap);
    QJsonDocument jsonDocument(jsonObject);
    QByteArray dataToSend = jsonDocument.toJson(QJsonDocument::Compact);

    QString serverAddress = "8.140.225.6";
    quint16 port = 55000;
    qDebug() << "发送的 JSON 数据:" << QString(dataToSend);

    if (sendJsonData(tcpSocket, serverAddress, port, dataToSend, "patient_search.json")) {
        qDebug() << "数据发送成功";

        QByteArray responseData = readResponse(tcpSocket);
        if (!responseData.isEmpty()) {
            qDebug() << "收到服务器响应:" << QString(responseData);

            QJsonDocument jsonResponse = QJsonDocument::fromJson(responseData);
            if (jsonResponse.isNull() || !jsonResponse.isObject()) {
                qDebug() << "响应解析失败，收到数据:" << QString(responseData);
                qDebug() << "响应十六进制数据:" << responseData.toHex();
                QMessageBox::critical(this, "服务器响应错误", "无效响应格式");
                tcpSocket->disconnectFromHost();
                return;
            }

            QJsonObject responseObject = jsonResponse.object();
            qDebug() << "解析后的 JSON 对象:" << responseObject;
            QString status = responseObject.value("status").toString();

            if (status == "success") {
                QJsonObject resultObject = responseObject.value("result").toObject();
                QJsonObject patientInfo = resultObject.value("patient_info").toObject();

                // Update UI with patient information
                nameLabel->setText(patientInfo.value("name").toString());
                phoneLabel->setText(patientInfo.value("phone").toString());
                birthDateLabel->setText(patientInfo.value("birth_date").toString());
                idCardLabel->setText(patientInfo.value("id_card").toString());
                emailLabel->setText(patientInfo.value("email").toString());
                // Assuming medical_record and prescription are part of patient_info
                medicalRecordLabel->setText(patientInfo.value("medical_record").toString("未查询"));
                prescriptionLabel->setText(patientInfo.value("prescription").toString("未查询"));
            } else {
                QString message = responseObject.value("error").toString();
                QMessageBox::critical(this, "查询失败", message.isEmpty() ? "未知错误" : message);
                // Clear labels on failure
                nameLabel->setText("未查询");
                phoneLabel->setText("未查询");
                birthDateLabel->setText("未查询");
                idCardLabel->setText("未查询");
                emailLabel->setText("未查询");
                medicalRecordLabel->setText("未查询");
                prescriptionLabel->setText("未查询");
            }
        } else {
            qDebug() << "读取响应失败，错误:" << tcpSocket->errorString();
            QMessageBox::critical(this, "网络错误", "未收到服务器响应，错误：" + tcpSocket->errorString());
            // Clear labels on network error
            nameLabel->setText("未查询");
            phoneLabel->setText("未查询");
            birthDateLabel->setText("未查询");
            idCardLabel->setText("未查询");
            emailLabel->setText("未查询");
            medicalRecordLabel->setText("未查询");
            prescriptionLabel->setText("未查询");
        }

        tcpSocket->disconnectFromHost();
    } else {
        qDebug() << "数据发送失败，错误:" << tcpSocket->errorString();
        QMessageBox::critical(this, "网络错误", "数据发送失败：" + tcpSocket->errorString());
        // Clear labels on network error
        nameLabel->setText("未查询");
        phoneLabel->setText("未查询");
        birthDateLabel->setText("未查询");
        idCardLabel->setText("未查询");
        emailLabel->setText("未查询");
        medicalRecordLabel->setText("未查询");
        prescriptionLabel->setText("未查询");
    }
}

void PatientInfoWindow::onSocketConnected()
{
    qDebug() << "Successfully connected to the server.";
}

void PatientInfoWindow::onSocketDisconnected()
{
    qDebug() << "Disconnected from the server.";
}

void PatientInfoWindow::onSocketError(QAbstractSocket::SocketError socketError) {
    QString errorMsg;
    switch (socketError) {
    case QAbstractSocket::RemoteHostClosedError:
        errorMsg = "服务器关闭了连接，检查是否已接收响应";
        if (!tcpSocket->readAll().isEmpty()) {
            qDebug() << "忽略 RemoteHostClosedError，缓冲区仍有数据";
            return;
        }
        break;
    case QAbstractSocket::ConnectionRefusedError:
        errorMsg = "连接被拒绝，请确认服务器地址和端口";
        break;
    default:
        errorMsg = "网络错误：" + tcpSocket->errorString();
        break;
    }
    qDebug() << "Socket error:" << socketError << ", 描述:" << tcpSocket->errorString();
    qDebug() << "Socket 状态:" << tcpSocket->state();
    qDebug() << "缓冲区数据:" << QString(tcpSocket->readAll());
    QMessageBox::critical(this, "网络错误", errorMsg);
    // Clear labels on socket error
    nameLabel->setText("未查询");
    phoneLabel->setText("未查询");
    birthDateLabel->setText("未查询");
    idCardLabel->setText("未查询");
    emailLabel->setText("未查询");
    medicalRecordLabel->setText("未查询");
    prescriptionLabel->setText("未查询");
}
