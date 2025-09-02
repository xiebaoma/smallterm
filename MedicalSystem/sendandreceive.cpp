#include "sendandreceive.h"
#include <QDataStream>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>
#include <QTime>
#include <QElapsedTimer>

bool sendJsonData(QTcpSocket* socket, const QString &serverAddress, quint16 port, const QByteArray &jsonData, const QString &fileName) {
    if (socket->state() != QAbstractSocket::ConnectedState) {
        socket->connectToHost(serverAddress, port);
        if (!socket->waitForConnected(5000)) {
            qDebug() << "连接失败:" << socket->errorString();
            return false;
        }
    }
    socket->readAll();
    qDebug() << "已清空缓冲区";
    qDebug() << "已连接到服务器";

    QByteArray fileNameData = fileName.toUtf8();
    QDataStream stream(socket);
    stream.setByteOrder(QDataStream::BigEndian);

    // 发送文件名长度
    stream << static_cast<quint32>(fileNameData.size());
    qint64 sent1 = socket->write(fileNameData);
    qDebug() << "发送文件名:" << fileName << ", 字节数:" << sent1;

    // 发送数据大小
    stream << static_cast<quint32>(jsonData.size());
    qint64 sent2 = socket->write(jsonData);
    qDebug() << "发送JSON数据，字节数:" << sent2;

    if (sent1 <= 0 || sent2 <= 0) {
        qDebug() << "数据发送失败，错误:" << socket->errorString();
        return false;
    }

    qDebug() << "JSON 数据发送完成，内容:" << QString(jsonData);

    // 等待写入完成
    if (!socket->waitForBytesWritten(5000)) {
        qDebug() << "写入超时，错误:" << socket->errorString();
        return false;
    }

    return true;
}

// 新函数：读取响应（可以作为独立函数或集成到 LoginWindow）
QByteArray readResponse(QTcpSocket* socket) {
    QDataStream stream(socket);
    stream.setByteOrder(QDataStream::BigEndian);
    quint32 dataSize = 0;

    // 等待并读取数据长度
    if (!socket->waitForReadyRead(5000)) {
        qDebug() << "等待数据长度超时，错误:" << socket->errorString();
        return QByteArray();
    }
    stream >> dataSize;
    qDebug() << "预期数据长度:" << dataSize;

    // 读取指定长度的数据
    QByteArray respData;
    while (respData.size() < dataSize && socket->waitForReadyRead(1000)) {
        respData += socket->readAll();
    }

    if (respData.size() < dataSize) {
        qDebug() << "未收到完整数据，收到字节数:" << respData.size() << ", 预期:" << dataSize;
        return QByteArray();
    }

    qDebug() << "收到服务器响应:" << QString(respData);
    return respData;
}
