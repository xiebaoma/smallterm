#ifndef SEND_AND_RECEIVE_H
#define SEND_AND_RECEIVE_H

#include <QCoreApplication>
#include <QtNetwork/QTcpSocket>
#include <QFile>
#include <QFileInfo>
#include <QDataStream>
#include <QDebug>
#include <QEventLoop>
#include <QUuid>
#include <QString>
#include <QByteArray>

bool sendJsonData(QTcpSocket* socket, const QString &serverAddress, quint16 port,
                  const QByteArray &jsonData, const QString &fileName); ;
QByteArray readResponse(QTcpSocket* socket);

#endif // SEND_AND_RECEIVE_H
