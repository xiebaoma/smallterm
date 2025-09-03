#include "mainwindow_patient.h"
#include "ui_mainwindow_patient.h"
#include "sendandreceive.h"
#include <QJsonObject>
#include <QJsonDocument>
#include <QMessageBox>


MainWindow_patient::MainWindow_patient(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow_patient)
{
    ui->setupUi(this);
    initUI();
    setupConnections();


    //数据库连接槽函数
    tcpSocket = new QTcpSocket(this);
    connect(tcpSocket, &QTcpSocket::connected, this, &MainWindow_patient::onSocketConnected);
    connect(tcpSocket, &QTcpSocket::disconnected, this, &MainWindow_patient::onSocketDisconnected);
    connect(tcpSocket, &QTcpSocket::errorOccurred, this, &MainWindow_patient::onSocketError);
}

MainWindow_patient::~MainWindow_patient()
{
    delete ui;
}

void MainWindow_patient::initUI()
{
    // 设置窗口标题
    setWindowTitle("患者主界面");

    // 设置初始页面为主页
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow_patient::setupConnections()
{
    // 连接侧边栏按钮
    connect(ui->home_btn, &QPushButton::clicked, this, &MainWindow_patient::on_home_btn_clicked);
    connect(ui->info_btn, &QPushButton::clicked, this, &MainWindow_patient::on_info_btn_clicked);
    connect(ui->regist_btn, &QPushButton::clicked, this, &MainWindow_patient::on_regist_btn_clicked);
    connect(ui->history_btn, &QPushButton::clicked, this, &MainWindow_patient::on_history_btn_clicked);
    connect(ui->advice_btn, &QPushButton::clicked, this, &MainWindow_patient::on_advice_btn_clicked);
    connect(ui->presciption_btn, &QPushButton::clicked, this, &MainWindow_patient::on_presciption_btn_clicked);
    connect(ui->com_btn, &QPushButton::clicked, this, &MainWindow_patient::on_com_btn_clicked);

    // 连接个人信息页面按钮
    connect(ui->pushButton_info_edit, &QPushButton::clicked, this, &MainWindow_patient::on_pushButton_info_edit_clicked);
    connect(ui->pushButton_info_confirm, &QPushButton::clicked, this, &MainWindow_patient::on_pushButton_info_confirm_clicked);
    connect(ui->pushButton_info_back, &QPushButton::clicked, this, &MainWindow_patient::on_pushButton_info_back_clicked);

    // 连接挂号信息页面按钮
    //connect(ui->pushButton_reg_appoint, &QPushButton::clicked, this, &MainWindow_patient::on_pushButton_reg_appoint_clicked);
    connect(ui->pushButton_reg_window, &QPushButton::clicked, this, &MainWindow_patient::on_pushButton_reg_window_clicked);
    connect(ui->pushButton_reg_doctor, &QPushButton::clicked, this, &MainWindow_patient::on_pushButton_reg_doctor_clicked);
    connect(ui->pushButton_reg_back, &QPushButton::clicked, this, &MainWindow_patient::on_pushButton_reg_back_clicked);

    // 连接医生信息页面按钮
    //connect(ui->pushButton_docdetail, &QPushButton::clicked, this, &MainWindow_patient::on_pushButton_docdetail_clicked);
    connect(ui->pushButton_regdoctor_back, &QPushButton::clicked, this, &MainWindow_patient::on_pushButton_regdoctor_back_clicked);
    connect(ui->pushButton_searchdoctor, &QPushButton::clicked, this, &MainWindow_patient::on_pushButton_searchdoctor_clicked);

    // 连接医生详情页面按钮
    //connect(ui->pushButton_doctor_close, &QPushButton::clicked, this, &MainWindow_patient::on_pushButton_doctor_close_clicked);

    // 连接窗口挂号页面按钮
    connect(ui->pushButton_window_confirm, &QPushButton::clicked, this, &MainWindow_patient::on_pushButton_window_confirm_clicked);
    connect(ui->pushButton_window_back, &QPushButton::clicked, this, &MainWindow_patient::on_pushButton_window_back_clicked);

    // 连接病历信息页面按钮
    connect(ui->pushButton_history_back, &QPushButton::clicked, this, &MainWindow_patient::on_pushButton_history_back_clicked);

    // 连接医嘱信息页面按钮
    connect(ui->pushButton_advicedetail, &QPushButton::clicked, this, &MainWindow_patient::on_pushButton_advicedetail_clicked);
    connect(ui->pushButton_advice_back, &QPushButton::clicked, this, &MainWindow_patient::on_pushButton_advice_back_clicked);

    // 连接处方信息页面按钮
    connect(ui->pushButton_prescription_detail, &QPushButton::clicked, this, &MainWindow_patient::on_pushButton_prescription_detail_clicked);
    connect(ui->pushButton_prescription_back, &QPushButton::clicked, this, &MainWindow_patient::on_pushButton_prescription_back_clicked);

    // 连接医患沟通页面按钮
    connect(ui->pushButton_send, &QPushButton::clicked, this, &MainWindow_patient::on_pushButton_send_clicked);
    connect(ui->pushButton_com_back, &QPushButton::clicked, this, &MainWindow_patient::on_pushButton_com_back_clicked);
}

// 侧边栏按钮点击事件实现
void MainWindow_patient::on_home_btn_clicked() { ui->stackedWidget->setCurrentIndex(0); }
void MainWindow_patient::on_info_btn_clicked() { ui->stackedWidget->setCurrentIndex(1); }
void MainWindow_patient::on_regist_btn_clicked() { ui->stackedWidget->setCurrentIndex(2); }
void MainWindow_patient::on_history_btn_clicked() { ui->stackedWidget->setCurrentIndex(7); }
void MainWindow_patient::on_advice_btn_clicked() { ui->stackedWidget->setCurrentIndex(8); }
void MainWindow_patient::on_presciption_btn_clicked() { ui->stackedWidget->setCurrentIndex(9); }
void MainWindow_patient::on_com_btn_clicked() { ui->stackedWidget->setCurrentIndex(10); }

// 个人信息页面
void MainWindow_patient::on_pushButton_info_edit_clicked()
{
    // 启用编辑功能

    ui->lineEdit_pname->setEnabled(true);
    ui->lineEdit_pbirthdate->setEnabled(true);
    ui->lineEdit_pid->setEnabled(true);
    ui->lineEdit_pphone->setEnabled(true);
    ui->lineEdit_pemail->setEnabled(true);
}

void MainWindow_patient::on_pushButton_info_confirm_clicked()
{
    QMap<QString, QVariant> variantMap;
    QString oldPhone = ui->lineEdit_oldPhone->text();
    QString newName = ui->lineEdit_pname->text();
    QString newBirthdate = ui->lineEdit_pbirthdate->text();
    QString newID = ui->lineEdit_pid->text();
    QString newPhone = ui->lineEdit_pphone->text();
    QString newEmail = ui->lineEdit_pemail->text();

    // 验证空输入
    if (oldPhone.isEmpty()  || newName.isEmpty() || newID.isEmpty() ||
        newPhone.isEmpty()) {
        QMessageBox::information(this, "输入错误","输入不能为空");
        return;
    }

    // 将患者输入数据组织成 QMap

    variantMap["old_phone"] = oldPhone;
    variantMap["reset_patient_information"] = "1";
    variantMap["new_name"] = newName;
    variantMap["new_birth_date"] = newBirthdate;
    variantMap["new_id_card"] = newID;
    variantMap["new_phone"] =  newPhone;
    variantMap["new_email"] = newEmail;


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
                QMessageBox::information(this, "查询成功", "查询成功");

            } else {
                QMessageBox::warning(this, "查询失败", message.isEmpty() ? "未知错误" : message);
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

void MainWindow_patient::on_pushButton_info_back_clicked()
{
    ui->stackedWidget->setCurrentIndex(0); // 返回主页
}

// 挂号信息页面
/*void MainWindow_patient::on_pushButton_reg_appoint_clicked()
{
    ui->stackedWidget->setCurrentIndex(6); // 切换到预约挂号页面
}
*/

void MainWindow_patient::on_pushButton_reg_window_clicked()
{
    ui->stackedWidget->setCurrentIndex(5); // 切换到窗口挂号页面
}

void MainWindow_patient::on_pushButton_reg_doctor_clicked()
{
    ui->stackedWidget->setCurrentIndex(3); // 切换到医生信息页面
}

void MainWindow_patient::on_pushButton_reg_back_clicked()
{
    ui->stackedWidget->setCurrentIndex(0); // 返回主页
}

// 医生信息页面
/*void MainWindow_patient::on_pushButton_docdetail_clicked()
{
    ui->stackedWidget->setCurrentIndex(4); // 切换到医生详情页面
}*/

void MainWindow_patient::on_pushButton_regdoctor_back_clicked()
{
    ui->stackedWidget->setCurrentIndex(2); // 返回挂号信息页面
}

// 医生详情页面
/*void MainWindow_patient::on_pushButton_doctor_close_clicked()
{
    ui->stackedWidget->setCurrentIndex(3); // 返回医生信息页面
}*/

// 窗口挂号页面
void MainWindow_patient::on_pushButton_window_confirm_clicked()
{
    // TODO: 实现窗口挂号确认逻辑
    QString office = ui->lineEdit_window_office->text();
    QString doctorName = ui->lineEdit_window_dname->text();
    QString cost = ui->lineEdit_window_cost->text();

    // 挂号逻辑...
}

void MainWindow_patient::on_pushButton_window_back_clicked()
{
    ui->stackedWidget->setCurrentIndex(2); // 返回挂号信息页面
}

// 其他页面的返回按钮实现
void MainWindow_patient::on_pushButton_history_back_clicked() { ui->stackedWidget->setCurrentIndex(0); }
void MainWindow_patient::on_pushButton_advice_back_clicked() { ui->stackedWidget->setCurrentIndex(0); }
void MainWindow_patient::on_pushButton_prescription_back_clicked() { ui->stackedWidget->setCurrentIndex(0); }
void MainWindow_patient::on_pushButton_com_back_clicked() { ui->stackedWidget->setCurrentIndex(0); }





// 其他功能按钮的占位实现
void MainWindow_patient::on_pushButton_advicedetail_clicked()
{
    // TODO: 实现查看医嘱详情
}

void MainWindow_patient::on_pushButton_prescription_detail_clicked()
{
    // TODO: 实现查看处方详情
}

void MainWindow_patient::on_pushButton_send_clicked()
{
    // TODO: 实现发送消息功能
    QString suggestion = ui->lineEdit_psuggest->text();
    // 发送逻辑...
}

void MainWindow_patient::onSocketConnected()
{
    qDebug() << "Successfully connected to the server.";
    // 可以在这里做一些界面提示，比如状态栏信息
}

void MainWindow_patient::onSocketDisconnected()
{
    qDebug() << "Disconnected from the server.";
}

void MainWindow_patient::onSocketError(QAbstractSocket::SocketError socketError) {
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

void MainWindow_patient::on_pushButton_searchdoctor_clicked()
{
    QMap<QString, QVariant> variantMap;

    QString doctorName = ui->doctorsearchEdit->text();

    // 验证空输入
    if (doctorName.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "医生名字为空");
        return;
    }

    // 将医生输入数据组织成 QMap
    variantMap["query_doctor_info"] = true;
    variantMap["doctor_name"] = doctorName;

    // 将 QMap 转换为 JSON 格式的 QByteArray
    QJsonObject jsonObject = QJsonObject::fromVariantMap(variantMap);
    QJsonDocument jsonDocument(jsonObject);
    QByteArray dataToSend = jsonDocument.toJson(QJsonDocument::Compact);

    QString serverAddress = "8.140.225.6";
    quint16 port = 55000;
    qDebug() << "发送的 JSON 数据:" << QString(dataToSend);

    if (sendJsonData(tcpSocket, serverAddress, port, dataToSend, "doctor_search.json")) {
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

            qDebug() << "1";

            if (status == "success") {
                QJsonObject resultObject = responseObject.value("result").toObject();
                QJsonObject doctorInfo = resultObject.value("doctor_info").toObject();

                qDebug() << "ddsfdfs";

                // Update UI with doctor information
                ui->Label_dname->setText(doctorInfo.value("name").toString());
                ui->Label_deID->setText(doctorInfo.value("employee_id").toString());
                ui->Label_department->setText(doctorInfo.value("department").toString());
                ui->Label_max_patients->setText(QString::number(doctorInfo.value("max_patients").toInt()));
                ui->Label_work_schedule->setText(doctorInfo.value("work_schedule").toString());
                ui->Label_fee->setText(QString::number(doctorInfo.value("fee").toDouble(), 'f', 2));
                // Assuming medical_record and prescription are part of patient_info

            } else {

                qDebug() << "2";
                QString message = responseObject.value("error").toString();
                QMessageBox::critical(this, "查询失败", message.isEmpty() ? "未知错误" : message);
                // Clear labels on failure
                ui->Label_dname->setText("未查询");
                ui->Label_deID->setText("未查询");
                ui->Label_department->setText("未查询");
                ui->Label_max_patients->setText("未查询");
                ui->Label_work_schedule->setText("未查询");
                ui->Label_fee->setText("未查询");
            }
        } else {
            qDebug() << "读取响应失败，错误:" << tcpSocket->errorString();
            QMessageBox::critical(this, "网络错误", "未收到服务器响应，错误：" + tcpSocket->errorString());
            // Clear labels on network error
            ui->Label_dname->setText("未查询");
            ui->Label_deID->setText("未查询");
            ui->Label_department->setText("未查询");
            ui->Label_max_patients->setText("未查询");
            ui->Label_work_schedule->setText("未查询");
            ui->Label_fee->setText("未查询");

        }

        tcpSocket->disconnectFromHost();
    } else {
        qDebug() << "数据发送失败，错误:" << tcpSocket->errorString();
        QMessageBox::critical(this, "网络错误", "数据发送失败：" + tcpSocket->errorString());
        // Clear labels on network error
        ui->Label_dname->setText("未查询");
        ui->Label_deID->setText("未查询");
        ui->Label_department->setText("未查询");
        ui->Label_max_patients->setText("未查询");
        ui->Label_work_schedule->setText("未查询");
        ui->Label_fee->setText("未查询");

    }

}

