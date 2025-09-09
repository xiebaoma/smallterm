#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // 设置应用程序属性
    app.setApplicationName("拼图大师");
    app.setApplicationVersion("1.0");
    app.setOrganizationName("JigsawMaster");



    // 创建并显示主窗口
    MainWindow window;
    window.show();

    return app.exec();
}
