#include "loginwindow.h"
#include "doctormainwindow.h"
#include "mainwindow_patient.h"
#include <QWidget>
#include <QMessageBox>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QFile>
#include <QTextStream>
#include <QHostAddress>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>

LoginWindow::LoginWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // 设置窗口标题和大小、样式
    setWindowTitle("用户登录");
    resize(400, 400);
    setStyleSheet("QMainWindow { background-color: #f0f4f8; }");

    // 创建中心部件和主垂直布局
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(10);

    // 创建表单布局
    QFormLayout *formLayout = new QFormLayout();
    formLayout->setSpacing(10);

    // 角色选择
    roleCombo = new QComboBox(centralWidget);
    roleCombo->addItems({"患者", "医生"});
    roleCombo->setStyleSheet("QComboBox { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }");
    formLayout->addRow("角色:", roleCombo);

    // 账号输入框
    accountLabel = new QLabel("手机号:", centralWidget);
    accountLabel->setStyleSheet("font: 14px 'Arial'; color: #333;");
    accountEdit = new QLineEdit(centralWidget);
    accountEdit->setPlaceholderText("请输入手机号");
    accountEdit->setStyleSheet(
        "QLineEdit { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }"
        "QLineEdit:focus { border-color: #007bff; }");
    formLayout->addRow(accountLabel, accountEdit);

    // 密码输入框
    QLabel *passwordLabel = new QLabel("密码:", centralWidget);
    passwordLabel->setStyleSheet("font: 14px 'Arial'; color: #333;");
    passwordEdit = new QLineEdit(centralWidget);
    passwordEdit->setEchoMode(QLineEdit::Password);
    passwordEdit->setPlaceholderText("请输入密码");
    passwordEdit->setStyleSheet(
        "QLineEdit { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }"
        "QLineEdit:focus { border-color: #007bff; }");
    formLayout->addRow(passwordLabel, passwordEdit);

    // 登录按钮
    loginButton = new QPushButton("登录", centralWidget);
    loginButton->setStyleSheet(
        "QPushButton { background-color: #007bff; color: white; border-radius: 5px; padding: 8px; font: 14px 'Arial'; }"
        "QPushButton:hover { background-color: #0056b3; }"
        "QPushButton:pressed { background-color: #003d80; }");
    formLayout->addRow(loginButton);

    // 注册按钮
    registerButton = new QPushButton("注册", centralWidget);
    registerButton->setStyleSheet(
        "QPushButton { background-color: #28a745; color: white; border-radius: 5px; padding: 8px; font: 14px 'Arial'; }"
        "QPushButton:hover { background-color: #218838; }"
        "QPushButton:pressed { background-color: #1e7e34; }");
    formLayout->addRow(registerButton);

    // 重置密码按钮
    resetPasswordButton = new QPushButton("重置密码", centralWidget);
    resetPasswordButton->setStyleSheet(
        "QPushButton { background-color: #dc3545; color: white; border-radius: 5px; padding: 8px; font: 14px 'Arial'; }"
        "QPushButton:hover { background-color: #c82333; }"
        "QPushButton:pressed { background-color: #bd2130; }");
    formLayout->addRow(resetPasswordButton);

    // 居中布局、设置中心部件
    mainLayout->addStretch();
    mainLayout->addLayout(formLayout);
    mainLayout->addStretch();
    setCentralWidget(centralWidget);

    // 连接信号和槽
    connect(loginButton, &QPushButton::clicked, this, &LoginWindow::onLoginClicked);
    connect(registerButton, &QPushButton::clicked, this, &LoginWindow::onRegisterClicked);
    connect(resetPasswordButton, &QPushButton::clicked, this, &LoginWindow::onResetPasswordClicked);
    connect(roleCombo, &QComboBox::currentTextChanged, this, &LoginWindow::onRoleChanged);

    tcpSocket = new QTcpSocket(this);
    connect(tcpSocket, &QTcpSocket::connected, this, &LoginWindow::onSocketConnected);
    connect(tcpSocket, &QTcpSocket::disconnected, this, &LoginWindow::onSocketDisconnected);
    connect(tcpSocket, &QTcpSocket::errorOccurred, this, &LoginWindow::onSocketError);
    connect(tcpSocket, &QTcpSocket::readyRead, this, &LoginWindow::onSocketReadyRead);
}

LoginWindow::~LoginWindow()
{
}



void LoginWindow::onRoleChanged(const QString &role)
{
    // 动态更新账号标签和占位符
    if (role == "患者") {
        accountLabel->setText("手机号:");
        accountEdit->setPlaceholderText("请输入手机号");
    } else {
        accountLabel->setText("工号:");
        accountEdit->setPlaceholderText("请输入工号");
    }
}

void LoginWindow::onLoginClicked()
{
    QString role = roleCombo->currentText();
    QString account = accountEdit->text();
    QString password = passwordEdit->text();

    if (account.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "账号或密码不能为空！");
        return;
    }
    /*
    *const QString serverIP = "192.168.1.100";
    const quint16 serverPort = 8888;
    // 如果 socket 已经连接，先断开
    if (tcpSocket->state() == QAbstractSocket::ConnectedState) {
        tcpSocket->disconnectFromHost();
        if (tcpSocket->state() != QAbstractSocket::UnconnectedState) {
            tcpSocket->waitForDisconnected(1000); // 等待断开连接
        }
    }
    // 连接到服务器
    tcpSocket->connectToHost(serverIP, serverPort);
    // 等待连接建立，超时5秒
    if (!tcpSocket->waitForConnected(5000)) {
        QMessageBox::warning(this, "网络错误", "无法连接到服务器：" + tcpSocket->errorString());
        return;
    }

    // 将用户输入数据组织成 QMap
    QMap<QString, QString> parameters;
    parameters["role"] = role;
    parameters["account"] = account;
    parameters["password"] = password;
    QMap<QString, QVariant> variantMap;
    for (auto it = parameters.constBegin(); it != parameters.constEnd(); ++it) {
        variantMap.insert(it.key(), QVariant(it.value()));
    }

    // 将 QMap 转换为 JSON 格式的 QByteArray
    QJsonObject jsonObject = QJsonObject::fromVariantMap(variantMap);
    QJsonDocument jsonDocument(jsonObject);
    QByteArray dataToSend = jsonDocument.toJson(QJsonDocument::Compact);

    // 发送数据
    tcpSocket->write(dataToSend);
    tcpSocket->flush(); // 确保数据立即发送

    QMessageBox::information(this, "数据已发送", "登录信息已发送到服务器。请等待验证结果。");
    */

    // TODO: 患者：验证手机号和密码
    // TODO: 医生：验证工号和密码
    // 登录信息

    //TODO：验证失败
    //跳转到患者/医生界面
    if(role == "医生"){
        LoginWindow::jumpToDoctorWindow();
    }

    if(role == "患者"){
        LoginWindow::jumpToPatientWindow();
    }


}

void LoginWindow::onRegisterClicked()
{
    RegisterWindow *registerWindow = new RegisterWindow(this);
    registerWindow->show();
    this->hide();
}

void LoginWindow::onResetPasswordClicked()
{
    ResetPasswordWindow *resetPasswordWindow = new ResetPasswordWindow(this);
    resetPasswordWindow->show();
    this->hide();
}

void LoginWindow::jumpToDoctorWindow()
{
    DoctorMainWindow *doctorwindow = new DoctorMainWindow(this);
    doctorwindow->show();
    this->hide();

}

void LoginWindow::jumpToPatientWindow()
{
    MainWindow_patient *mainwindow_patient = new MainWindow_patient(this);
    mainwindow_patient->show();
    this->hide();
}
void LoginWindow::onSocketConnected()
{
    qDebug() << "Successfully connected to the server.";
    // 可以在这里做一些界面提示，比如状态栏信息
}

void LoginWindow::onSocketDisconnected()
{
    qDebug() << "Disconnected from the server.";
}

void LoginWindow::onSocketError(QAbstractSocket::SocketError socketError)
{
    Q_UNUSED(socketError);
    QMessageBox::critical(this, "网络错误", "发生套接字错误：" + tcpSocket->errorString());
    qDebug() << "Socket error:" << tcpSocket->errorString();
}

void LoginWindow::onSocketReadyRead()
{
    // 从服务器接收数据
    QByteArray responseData = tcpSocket->readAll();
    qDebug() << "Server response:" << responseData;

    // 解析服务器返回的 JSON 数据
    QJsonDocument jsonResponse = QJsonDocument::fromJson(responseData);
    if (jsonResponse.isNull() || !jsonResponse.isObject()) {
        QMessageBox::critical(this, "服务器响应错误", "服务器返回了无效数据。");
        return;
    }

    QJsonObject responseObject = jsonResponse.object();
    bool success = responseObject.value("success").toBool();
    QString message = responseObject.value("message").toString();

    // 根据服务器返回的 success 字段判断登录是否成功
    if (success) {
        QMessageBox::information(this, "登录成功", "欢迎！进入主页面（角色：" + roleCombo->currentText() + "）");
        if(roleCombo->currentText() == "医生"){
            jumpToDoctorWindow();
        } else {
            jumpToPatientWindow();
        }
        this->hide();
    } else {
        QMessageBox::warning(this, "登录失败", message);
    }
}
