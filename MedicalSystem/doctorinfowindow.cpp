#include "doctormainwindow.h"
#include "sendandreceive.h"

DoctorInfoWindow::DoctorInfoWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("个人信息修改");
    resize(450, 600);
    setStyleSheet(
        "QMainWindow {"
        "    background-color: #e6ecf2;"
        "    font-family: 'Segoe UI', Arial, sans-serif;"
        "}"
        "QLabel {"
        "    font-size: 14px;"
        "    color: #2c3e50;"
        "    font-weight: 500;"
        "}"
        "QTableWidget {"
        "    background-color: #ffffff;"
        "    border: 1px solid #bdc3c7;"
        "    border-radius: 6px;"
        "    font-size: 13px;"
        "}"
        "QTableWidget::item {"
        "    padding: 8px;"
        "}"
        "QTableWidget::item:selected {"
        "    background-color: #3498db;"
        "    color: white;"
        "}"
        "QTextEdit, QLineEdit {"
        "    padding: 8px;"
        "    font-size: 14px;"
        "    border: 1px solid #bdc3c7;"
        "    border-radius: 6px;"
        "    background-color: #ffffff;"
        "}"
        "QTextEdit:focus, QLineEdit:focus {"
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
    QVBoxLayout *vlayout = new QVBoxLayout(centralWidget);
    vlayout->setContentsMargins(20, 20, 20, 20);
    vlayout->setSpacing(15);

    QFormLayout *mainLayout = new QFormLayout(centralWidget);

    oldEmployeeIDLabel = new QLabel("旧工号:", centralWidget);
    oldEmployeeIDLabel->setStyleSheet("font: 14px 'Arial'; color: #333;");
    oldEmployeeIDEdit = new QLineEdit(centralWidget);
    oldEmployeeIDEdit->setPlaceholderText("请输入旧工号");
    oldEmployeeIDEdit->setStyleSheet("QLineEdit { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }");
    mainLayout->addRow(oldEmployeeIDLabel, oldEmployeeIDEdit);


    employeeIDLabel = new QLabel("工号:", centralWidget);
    employeeIDLabel->setStyleSheet("font: 14px 'Arial'; color: #333;");
    employeeIDEdit = new QLineEdit(centralWidget);
    employeeIDEdit->setPlaceholderText("请输入新工号");
    employeeIDEdit->setStyleSheet("QLineEdit { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }");
    mainLayout->addRow(employeeIDLabel, employeeIDEdit);

    departmentLabel = new QLabel("科室:", centralWidget);
    departmentLabel->setStyleSheet("font: 14px 'Arial'; color: #333;");
    departmentEdit = new QLineEdit(centralWidget);
    departmentEdit->setPlaceholderText("请输入新科室");
    departmentEdit->setStyleSheet("QLineEdit { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }");
    mainLayout->addRow(departmentLabel, departmentEdit);


    workTimeLabel = new QLabel("上班时间:", centralWidget);
    workTimeLabel->setStyleSheet("font: 14px 'Arial'; color: #333;");
    workTimeEdit = new QLineEdit(centralWidget);
    workTimeEdit->setPlaceholderText("请输入上班时间");
    workTimeEdit->setStyleSheet("QLineEdit { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }");
    mainLayout->addRow(workTimeLabel, workTimeEdit);

    registeredFeeLabel = new QLabel("挂号费用:", centralWidget);
    registeredFeeLabel->setStyleSheet("font: 14px 'Arial'; color: #333;");
    registeredFeeEdit = new QLineEdit(centralWidget);
    registeredFeeEdit->setPlaceholderText("挂号费用");
    registeredFeeEdit->setStyleSheet("QLineEdit { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }");
    mainLayout->addRow(registeredFeeLabel, registeredFeeEdit);

    doctorPhotoLabel = new QLabel("照片:", centralWidget);
    doctorPhotoLabel->setStyleSheet("font: 14px 'Arial'; color: #333;");
    doctorPhotoEdit = new QLineEdit(centralWidget);
    doctorPhotoEdit->setPlaceholderText("选择照片文件");
    doctorPhotoEdit->setStyleSheet("QLineEdit { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }");
    photoButton = new QPushButton("选择", centralWidget);
    photoButton->setStyleSheet(
        "QPushButton { background-color: #6c757d; color: white; border-radius: 5px; padding: 8px; font: 14px 'Arial'; }"
        "QPushButton:hover { background-color: #5a6268; }"
        "QPushButton:pressed { background-color: #4b545c; }");
    QHBoxLayout *photoLayout = new QHBoxLayout();
    photoLayout->addWidget(doctorPhotoEdit);
    photoLayout->addWidget(photoButton);
    mainLayout->addRow(doctorPhotoLabel, photoLayout);

    submitButton = new QPushButton("提交", centralWidget);
    submitButton->setStyleSheet(
        "QPushButton { background-color: #6c757d; color: white; border-radius: 5px; padding: 8px; font: 14px 'Arial'; }"
        "QPushButton:hover { background-color: #5a6268; }"
        "QPushButton:pressed { background-color: #4b545c; }");
    mainLayout->addRow(submitButton);

    returnButton = new QPushButton("返回", centralWidget);
    mainLayout->addRow(returnButton);

    vlayout->addStretch();
    vlayout->addLayout(mainLayout);
    vlayout->addStretch();

    setCentralWidget(centralWidget);


    connect(submitButton, &QPushButton::clicked, this, &DoctorInfoWindow::onSubmitClicked);
    connect(returnButton,&QPushButton::clicked,this,&DoctorInfoWindow::returnMainWindow);

    //数据库连接槽函数
    tcpSocket = new QTcpSocket(this);
    connect(tcpSocket, &QTcpSocket::connected, this, &DoctorInfoWindow::onSocketConnected);
    connect(tcpSocket, &QTcpSocket::disconnected, this, &DoctorInfoWindow::onSocketDisconnected);
    connect(tcpSocket, &QTcpSocket::errorOccurred, this, &DoctorInfoWindow::onSocketError);

}

void DoctorInfoWindow::returnMainWindow()
{
    parentWidget()->show();
    this->hide();
};

void DoctorInfoWindow::onSubmitClicked()
{
    QMap<QString, QVariant> variantMap;
    QString oldEmployeeID = oldEmployeeIDEdit->text();
    QString newEmployeeID = employeeIDEdit->text();
    QString newDepartment = departmentEdit->text();
    QString newWorkTime = workTimeEdit->text();
    QString newRegisteredFee = registeredFeeEdit->text();
    QString newPhotoPath = doctorPhotoEdit->text();

    // 验证空输入
    if (newEmployeeID.isEmpty()  || newDepartment.isEmpty() || newDepartment.isEmpty() ||
        newRegisteredFee.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "除照片外，所有字段均为必填项！");
        return;
    }

    // 将医生输入数据组织成 QMap

    variantMap["old_employee_id"] = oldEmployeeID;
    variantMap["reset_doctor_information"] = "1";
    variantMap["new_employee_id"] = newEmployeeID;
    variantMap["new_department"] = newDepartment;
    variantMap["new_work_schedule"] = newWorkTime;
    variantMap["new_fee"] =  newRegisteredFee;
    if (!newPhotoPath.isEmpty()) {
        variantMap["new_photo_path"] = newPhotoPath;
    }


    //文件格式转换与数据库连接

    // 将 QMap 转换为 JSON 格式的 QByteArray
    QJsonObject jsonObject = QJsonObject::fromVariantMap(variantMap);
    QJsonDocument jsonDocument(jsonObject);
    QByteArray dataToSend = jsonDocument.toJson(QJsonDocument::Compact);

    QString serverAddress = "8.140.225.6";
    quint16 port = 55000;
    qDebug() << "发送的 JSON 数据:" << QString(dataToSend);

    if (sendJsonData(tcpSocket, serverAddress, port, dataToSend, "login.json")) {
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
            QString message = responseObject.value("error").toString();

            if (status == "success") {
                QMessageBox::information(this, "修改成功", "欢迎！修改成功");

            } else {
                QMessageBox::warning(this, "修改失败", message.isEmpty() ? "未知错误" : message);
            }
        } else {
            qDebug() << "读取响应失败，错误:" << tcpSocket->errorString();
            QMessageBox::critical(this, "网络错误", "未收到服务器响应，错误：" + tcpSocket->errorString());
        }

        tcpSocket->disconnectFromHost();
    }
    else {
        qDebug() << "数据发送失败，错误:" << tcpSocket->errorString();
        QMessageBox::critical(this, "网络错误", "数据发送失败：" + tcpSocket->errorString());
    }
}

void DoctorInfoWindow::onSocketConnected()
{
    qDebug() << "Successfully connected to the server.";
    // 可以在这里做一些界面提示，比如状态栏信息
}

void DoctorInfoWindow::onSocketDisconnected()
{
    qDebug() << "Disconnected from the server.";
}

void DoctorInfoWindow::onSocketError(QAbstractSocket::SocketError socketError) {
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
}
