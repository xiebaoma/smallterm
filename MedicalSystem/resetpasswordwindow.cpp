#include "loginwindow.h"
#include "sendandreceive.h"
#include <QMessageBox>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QRegularExpression>
#include <QFile>
#include <QTextStream>

ResetPasswordWindow::ResetPasswordWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // 设置窗口标题和大小
    setWindowTitle("重置密码");
    resize(400, 400);

    // 设置窗口背景样式
    setStyleSheet("QMainWindow { background-color: #f0f4f8; }");

    // 创建中心部件和主垂直布局
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(10);

    // 角色选择
    roleCombo = new QComboBox(centralWidget);
    roleCombo->addItems({"患者", "医生"});
    roleCombo->setStyleSheet("QComboBox { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }");
    mainLayout->addWidget(new QLabel("角色:", centralWidget));
    mainLayout->addWidget(roleCombo);

    // 创建堆叠窗口
    stackedWidget = new QStackedWidget(centralWidget);

    // 患者重置页面
    QWidget *patientWidget = new QWidget(centralWidget);
    QFormLayout *patientLayout = new QFormLayout(patientWidget);
    patientLayout->setSpacing(10);

    patientNameLabel = new QLabel("姓名:", centralWidget);
    patientNameLabel->setStyleSheet("font: 14px 'Arial'; color: #333;");
    patientNameEdit = new QLineEdit(centralWidget);
    patientNameEdit->setPlaceholderText("请输入姓名");
    patientNameEdit->setStyleSheet("QLineEdit { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }");
    patientLayout->addRow(patientNameLabel, patientNameEdit);

    patientIdCardLabel = new QLabel("身份证号:", centralWidget);
    patientIdCardLabel->setStyleSheet("font: 14px 'Arial'; color: #333;");
    patientIdCardEdit = new QLineEdit(centralWidget);
    patientIdCardEdit->setPlaceholderText("请输入18位身份证号");
    patientIdCardEdit->setStyleSheet("QLineEdit { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }");
    patientLayout->addRow(patientIdCardLabel, patientIdCardEdit);

    patientPhoneLabel = new QLabel("手机号:", centralWidget);
    patientPhoneLabel->setStyleSheet("font: 14px 'Arial'; color: #333;");
    patientPhoneEdit = new QLineEdit(centralWidget);
    patientPhoneEdit->setPlaceholderText("请输入11位手机号");
    patientPhoneEdit->setStyleSheet("QLineEdit { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }");
    patientLayout->addRow(patientPhoneLabel, patientPhoneEdit);

    patientBirthdateLabel = new QLabel("出生日期:", centralWidget);
    patientBirthdateLabel->setStyleSheet("font: 14px 'Arial'; color: #333;");
    patientBirthdateEdit = new QLineEdit(centralWidget);
    patientBirthdateEdit->setPlaceholderText("格式：YYYY-MM-DD");
    patientBirthdateEdit->setStyleSheet("QLineEdit { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }");
    patientLayout->addRow(patientBirthdateLabel, patientBirthdateEdit);

    patientOldPasswordLabel = new QLabel("原密码:", centralWidget);
    patientOldPasswordLabel->setStyleSheet("font: 14px 'Arial'; color: #333;");
    patientOldPasswordEdit = new QLineEdit(centralWidget);
    patientOldPasswordEdit->setEchoMode(QLineEdit::Password);
    patientOldPasswordEdit->setPlaceholderText("请输入原密码");
    patientOldPasswordEdit->setStyleSheet("QLineEdit { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }");
    patientLayout->addRow(patientOldPasswordLabel, patientOldPasswordEdit);

    patientNewPasswordLabel = new QLabel("新密码:", centralWidget);
    patientNewPasswordLabel->setStyleSheet("font: 14px 'Arial'; color: #333;");
    patientNewPasswordEdit = new QLineEdit(centralWidget);
    patientNewPasswordEdit->setEchoMode(QLineEdit::Password);
    patientNewPasswordEdit->setPlaceholderText("请输入新密码");
    patientNewPasswordEdit->setStyleSheet("QLineEdit { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }");
    patientLayout->addRow(patientNewPasswordLabel, patientNewPasswordEdit);

    stackedWidget->addWidget(patientWidget);

    // 医生重置页面
    QWidget *doctorWidget = new QWidget(centralWidget);
    QFormLayout *doctorLayout = new QFormLayout(doctorWidget);
    doctorLayout->setSpacing(10);

    doctorNameLabel = new QLabel("姓名:", centralWidget);
    doctorNameLabel->setStyleSheet("font: 14px 'Arial'; color: #333;");
    doctorNameEdit = new QLineEdit(centralWidget);
    doctorNameEdit->setPlaceholderText("请输入姓名");
    doctorNameEdit->setStyleSheet("QLineEdit { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }");
    doctorLayout->addRow(doctorNameLabel, doctorNameEdit);

    doctorEmployeeIdLabel = new QLabel("工号:", centralWidget);
    doctorEmployeeIdLabel->setStyleSheet("font: 14px 'Arial'; color: #333;");
    doctorEmployeeIdEdit = new QLineEdit(centralWidget);
    doctorEmployeeIdEdit->setPlaceholderText("请输入工号");
    doctorEmployeeIdEdit->setStyleSheet("QLineEdit { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }");
    doctorLayout->addRow(doctorEmployeeIdLabel, doctorEmployeeIdEdit);

    doctorDepartmentLabel = new QLabel("科室:", centralWidget);
    doctorDepartmentLabel->setStyleSheet("font: 14px 'Arial'; color: #333;");
    doctorDepartmentCombo = new QComboBox(centralWidget);
    doctorDepartmentCombo->addItems({"内科", "外科", "儿科", "急诊"});
    doctorDepartmentCombo->setStyleSheet("QComboBox { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }");
    doctorLayout->addRow(doctorDepartmentLabel, doctorDepartmentCombo);

    doctorAdminCodeLabel = new QLabel("管理员验证码:", centralWidget);
    doctorAdminCodeLabel->setStyleSheet("font: 14px 'Arial'; color: #333;");
    doctorAdminCodeEdit = new QLineEdit(centralWidget);
    doctorAdminCodeEdit->setPlaceholderText("请输入验证码");
    doctorAdminCodeEdit->setStyleSheet("QLineEdit { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }");
    doctorLayout->addRow(doctorAdminCodeLabel, doctorAdminCodeEdit);

    doctorOldPasswordLabel = new QLabel("原密码:", centralWidget);
    doctorOldPasswordLabel->setStyleSheet("font: 14px 'Arial'; color: #333;");
    doctorOldPasswordEdit = new QLineEdit(centralWidget);
    doctorOldPasswordEdit->setEchoMode(QLineEdit::Password);
    doctorOldPasswordEdit->setPlaceholderText("请输入原密码");
    doctorOldPasswordEdit->setStyleSheet("QLineEdit { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }");
    doctorLayout->addRow(doctorOldPasswordLabel, doctorOldPasswordEdit);

    doctorNewPasswordLabel = new QLabel("新密码:", centralWidget);
    doctorNewPasswordLabel->setStyleSheet("font: 14px 'Arial'; color: #333;");
    doctorNewPasswordEdit = new QLineEdit(centralWidget);
    doctorNewPasswordEdit->setEchoMode(QLineEdit::Password);
    doctorNewPasswordEdit->setPlaceholderText("请输入新密码");
    doctorNewPasswordEdit->setStyleSheet("QLineEdit { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }");
    doctorLayout->addRow(doctorNewPasswordLabel, doctorNewPasswordEdit);

    stackedWidget->addWidget(doctorWidget);

    // 添加堆叠窗口到主布局
    mainLayout->addWidget(stackedWidget);

    // 提交按钮
    submitButton = new QPushButton("提交", centralWidget);
    submitButton->setStyleSheet(
        "QPushButton { background-color: #007bff; color: white; border-radius: 5px; padding: 8px; font: 14px 'Arial'; }"
        "QPushButton:hover { background-color: #0056b3; }"
        "QPushButton:pressed { background-color: #003d80; }");
    mainLayout->addWidget(submitButton);

    // 返回登录按钮
    returnLoginButton = new QPushButton("返回登录", centralWidget);
    returnLoginButton->setStyleSheet(
        "QPushButton { background-color: #6c757d; color: white; border-radius: 5px; padding: 8px; font: 14px 'Arial'; }"
        "QPushButton:hover { background-color: #5a6268; }"
        "QPushButton:pressed { background-color: #4b545c; }");
    mainLayout->addWidget(returnLoginButton);

    // 居中布局
    mainLayout->addStretch();

    // 设置中心部件
    setCentralWidget(centralWidget);

    // 连接信号和槽
    connect(roleCombo, &QComboBox::currentTextChanged, this, &ResetPasswordWindow::onRoleChanged);
    connect(submitButton, &QPushButton::clicked, this, &ResetPasswordWindow::onSubmitClicked);
    connect(returnLoginButton, &QPushButton::clicked, this, &ResetPasswordWindow::onBackToLoginClicked);

    //数据库连接槽函数
    tcpSocket = new QTcpSocket(this);
    connect(tcpSocket, &QTcpSocket::connected, this, &ResetPasswordWindow::onSocketConnected);
    connect(tcpSocket, &QTcpSocket::disconnected, this, &ResetPasswordWindow::onSocketDisconnected);
    connect(tcpSocket, &QTcpSocket::errorOccurred, this, &ResetPasswordWindow::onSocketError);
}

ResetPasswordWindow::~ResetPasswordWindow()
{
}

void ResetPasswordWindow::onRoleChanged(const QString &role)
{
    stackedWidget->setCurrentIndex(role == "患者" ? 0 : 1);
}

void ResetPasswordWindow::onSubmitClicked()
{
    QString role = roleCombo->currentText();
    QMap<QString, QVariant> parameters;
    QString dirPath = "F:/CODE/QtProject/HospitalDatabase/";

    QDir dir(dirPath);
    if (!dir.exists()) {
        if (!dir.mkpath(".")) {
            QMessageBox::warning(this, "保存失败", "无法创建目录: " + dirPath);
            return;
        }
    }

    if (role == "患者") {
        QString name = patientNameEdit->text();
        QString idcard = patientIdCardEdit->text();
        QString phone = patientPhoneEdit->text();
        QString birthdate = patientBirthdateEdit->text();
        QString oldPassword = patientOldPasswordEdit->text();
        QString newPassword = patientNewPasswordEdit->text();

        // 验证空输入
        if (name.isEmpty() || idcard.isEmpty() || phone.isEmpty() || birthdate.isEmpty() || newPassword.isEmpty()) {
            QMessageBox::warning(this, "输入错误", "所有字段均为必填项！");
            return;
        }

        // 格式验证
        QRegularExpression birthdateRx("^\\d{4}-\\d{2}-\\d{2}$");
        QRegularExpression phoneRx("^\\d{11}$");
        if (!birthdateRx.match(birthdate).hasMatch()) {
            QMessageBox::warning(this, "格式错误", "出生日期格式应为 YYYY-MM-DD！");
            return;
        }
        if (idcard.length() != 18) {
            QMessageBox::warning(this, "格式错误", "身份证号应为18位！");
            return;
        }
        if (!phoneRx.match(phone).hasMatch()) {
            QMessageBox::warning(this, "格式错误", "手机号应为11位数字！");
            return;
        }

        // 收集参数
        parameters["reset_password"] = "1";
        parameters["name"] = name;
        parameters["id_card"] = idcard;
        parameters["phone"] = phone;
        parameters["birth_date"] = birthdate;
        parameters["old_password"] = oldPassword;
        parameters["new_password"] = newPassword;

    } else {
        QString name = doctorNameEdit->text();
        QString employeeId = doctorEmployeeIdEdit->text();
        QString department = doctorDepartmentCombo->currentText();
        QString adminCode = doctorAdminCodeEdit->text();
        QString oldPassword = doctorOldPasswordEdit->text();
        QString newPassword = doctorNewPasswordEdit->text();

        // 验证空输入
        if (name.isEmpty() || employeeId.isEmpty() || department.isEmpty() || adminCode.isEmpty() || newPassword.isEmpty()) {
            QMessageBox::warning(this, "输入错误", "所有字段均为必填项！");
            return;
        }

        // 验证管理员验证码
        if (adminCode != "123456") {
            QMessageBox::warning(this, "验证码错误", "管理员验证码错误！");
            return;
        }

        // 收集参数
        parameters["reset_password"] = "1";
        parameters["name"] = name;
        parameters["employee_id"] = employeeId;
        parameters["department"] = department;
        parameters["old_password"] = oldPassword;
        parameters["new_password"] = newPassword;

    }
    //文件格式转换与数据库连接
    // 将 QMap 转换为 JSON 格式的 QByteArray
    QJsonObject jsonObject = QJsonObject::fromVariantMap(parameters);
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
    } else {
        qDebug() << "数据发送失败，错误:" << tcpSocket->errorString();
        QMessageBox::critical(this, "网络错误", "数据发送失败：" + tcpSocket->errorString());
    }

}

void ResetPasswordWindow::onBackToLoginClicked()
{
    parentWidget()->show();
    this->close();
}

void ResetPasswordWindow::onSocketConnected()
{
    qDebug() << "Successfully connected to the server.";
    // 可以在这里做一些界面提示，比如状态栏信息
}

void ResetPasswordWindow::onSocketDisconnected()
{
    qDebug() << "Disconnected from the server.";
}

void ResetPasswordWindow::onSocketError(QAbstractSocket::SocketError socketError) {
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
