#include "doctormainwindow.h"

DoctorInfoWindow::DoctorInfoWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("个人信息");
    resize(450, 600);
    setStyleSheet(
        "QMainWindow {"
        "    background-color: #e6ecf2;"
        "    font-family: 'Segoe UI', Arial, sans-serif;"
        "}"
        "QLabel {"
        "    font-size: 14px;"
        "    color: #2c3e50;"
        "    font-weight: 500;"
        "}"
        "QTableWidget {"
        "    background-color: #ffffff;"
        "    border: 1px solid #bdc3c7;"
        "    border-radius: 6px;"
        "    font-size: 13px;"
        "}"
        "QTableWidget::item {"
        "    padding: 8px;"
        "}"
        "QTableWidget::item:selected {"
        "    background-color: #3498db;"
        "    color: white;"
        "}"
        "QTextEdit, QLineEdit {"
        "    padding: 8px;"
        "    font-size: 14px;"
        "    border: 1px solid #bdc3c7;"
        "    border-radius: 6px;"
        "    background-color: #ffffff;"
        "}"
        "QTextEdit:focus, QLineEdit:focus {"
        "    border: 1px solid #3498db;"
        "    background-color: #f8fcff;"
        "}"
        "QPushButton {"
        "    background-color: #3498db;"
        "    color: white;"
        "    font-size: 14px;"
        "    font-weight: bold;"
        "    padding: 10px 20px;"
        "    border: none;"
        "    border-radius: 6px;"
        "    min-width: 100px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #2980b9;"
        "}"
        "QPushButton:pressed {"
        "    background-color: #20638f;"
        "}"
        "QPushButton#returnButton {"
        "    background-color: #7f8c8d;"
        "}"
        "QPushButton#returnButton:hover {"
        "    background-color: #6d7676;"
        "}"
        "QPushButton#returnButton:pressed {"
        "    background-color: #596060;"
        "}"
        );

    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(centralWidget);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(15);

    QFormLayout *mainLayout = new QFormLayout(centralWidget);

    employeeIDLabel = new QLabel("工号:", centralWidget);
    employeeIDLabel->setStyleSheet("font: 14px 'Arial'; color: #333;");
    employeeIDEdit = new QLineEdit(centralWidget);
    employeeIDEdit->setPlaceholderText("请输入新工号");
    employeeIDEdit->setStyleSheet("QLineEdit { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }");
    mainLayout->addRow(employeeIDLabel, employeeIDEdit);

    employeeIDLabel = new QLabel("科室:", centralWidget);
    employeeIDLabel->setStyleSheet("font: 14px 'Arial'; color: #333;");
    employeeIDEdit = new QLineEdit(centralWidget);
    employeeIDEdit->setPlaceholderText("请输入新科室");
    employeeIDEdit->setStyleSheet("QLineEdit { border: 1px solid #ccc; border-radius: 5px; padding: 5px; }");
    mainLayout->addRow(employeeIDLabel, employeeIDEdit);


}
