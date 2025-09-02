#include "mainwindow.h"
#include "./SelfTest/ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onHealthAnalysisAction()
{
    HealthAnalysisDialog dialog(this);
    dialog.exec();
}
