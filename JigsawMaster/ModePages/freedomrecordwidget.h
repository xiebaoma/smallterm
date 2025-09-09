#ifndef FREEDOMRECORDWIDGET_H
#define FREEDOMRECORDWIDGET_H

#include <QWidget>
#include <QVector>
#include"../databaseManager.h"

QT_BEGIN_NAMESPACE
class QGroupBox;
class QComboBox;
class QPushButton;
class QTableWidget;
class QVBoxLayout;
class QHBoxLayout;
QT_END_NAMESPACE


class FreedomRecordWidget : public QWidget
{
    Q_OBJECT

public:
    explicit FreedomRecordWidget(QWidget *parent = nullptr);
    ~FreedomRecordWidget();

signals:
    void backToMainRequested();

private slots:
    void onFilterChanged();
    void onBackClicked();
    void refreshTable();

private:
    void setupUI();
    void setupConnections();
    void loadFilterOptions();
    QString getImageNameById(int imageId) const;

    // UI 组件
    QVBoxLayout *mainLayout;
    QGroupBox *filterGroupBox;
    QComboBox *imageComboBox;
    QComboBox *difficultyComboBox;
    QPushButton *filterButton;
    QPushButton *backButton;
    QTableWidget *recordsTable;

    // 数据
    QVector<FreedomRecord> currentRecords;
    QMap<int, QString> imageMap; // 图片ID到名称的映射
};

#endif // FREEDOMRECORDWIDGET_H
