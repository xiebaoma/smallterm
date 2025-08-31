#ifndef SEND_AND_RECEIVE_H
#define SEND_AND_RECEIVE_H
#include <QCoreApplication>
#include <QTcpSocket>
#include <QFile>
#include <QFileInfo>
#include <QDataStream>
#include <QDebug>
#include <QEventLoop>
#include <iostream>

bool sendJsonFile(const QString &serverAddress, quint16 port, const QString &filePath);
#endif // SEND_AND_RECEIVE_H
