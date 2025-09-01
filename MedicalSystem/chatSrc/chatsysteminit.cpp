#include "chatsysteminit.h"
#include "chatinitwindow.h"
#include "chatmainwindow.h"
#include <QApplication>
#include <QMessageBox>
ChatSystemInit::ChatSystemInit() {
    //初始化用户名的窗口
    ChatInitWindow chatinit;
    chatinit.show();

    QObject::connect(&chatinit, &ChatInitWindow::loginSuccess, [&](const QString &userId) {
        ChatMainWindow *mainWindow = new ChatMainWindow(userId, chatinit.getClient());
        mainWindow->show();
        chatinit.hide();

        QObject::connect(mainWindow, &ChatMainWindow::destroyed, [&]() {
            chatinit.show();
        });
    });
}
