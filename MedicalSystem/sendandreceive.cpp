#include "sendandreceive.h"
#include <QDataStream>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>
#include <QTime>
#include <QElapsedTimer>


bool sendJsonData(const QString &serverAddress, quint16 port, const QByteArray &jsonData, const QString &fileName)
{
    // 创建 TCP socket
    QTcpSocket socket;

    qDebug() << "正在连接到服务器" << serverAddress << ":" << port;
    socket.connectToHost(serverAddress, port);

    // 等待连接建立
    if (!socket.waitForConnected(5000))
    {
        qDebug() << "连接失败:" << socket.errorString();
        return false;
    }

    qDebug() << "已连接到服务器";

    // 获取文件名
    QByteArray fileNameData = fileName.toUtf8();

    qDebug() << "文件名:" << fileName;
    qDebug() << "数据大小:" << jsonData.size() << "字节";

    // 创建数据流来发送数据（网络字节序）
    QDataStream stream(&socket);
    stream.setByteOrder(QDataStream::BigEndian);

    // 发送文件名长度和文件名
    stream << static_cast<quint32>(fileNameData.size());
    socket.write(fileNameData);

    // 发送数据大小
    stream << static_cast<quint32>(jsonData.size());

    // 发送 JSON 数据内容
    socket.write(jsonData);

    qDebug() << "JSON 数据发送完成";
    qDebug() << "发送的 JSON 内容:";
    qDebug().noquote() << QString::fromUtf8(jsonData);

    // 等待数据发送完成
    socket.waitForBytesWritten(3000);
    socket.disconnectFromHost();

    if (socket.state() != QAbstractSocket::UnconnectedState)
    {
        socket.waitForDisconnected(3000);
    }

    qDebug() << "已断开连接";
    return true;
}
