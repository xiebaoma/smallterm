#ifndef CHAMPIONSHIPRECORDWIDGET_H
#define CHAMPIONSHIPRECORDWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QTableWidget>
#include <QSqlDatabase>
#include "../cloudrankingservice.h"

class ChampionshipRecordWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ChampionshipRecordWidget(QWidget *parent = nullptr);
    ~ChampionshipRecordWidget();

signals:
    void backToRecordMenu(); // Changed to return to record menu

private slots:
    void onBackClicked();
    void onDifficultyChanged(const QString &difficulty);
    void onRefreshClicked();

private:
    void setupUI();
    void setupConnections();
    QVBoxLayout *mainLayout;
    QLabel *titleLabel;
    QLabel *placeholderLabel;
    QPushButton *backButton;
    QPushButton *refreshButton;
    void loadTopRecords(const QString &difficulty);
    void loadTopRecordsFromCloud(const QString &difficulty);
    QComboBox *difficultyComboBox;
    QTableWidget *recordsTable;
    QSqlDatabase db;
    bool initDatabase();
    CloudRankingService *cloudService;
};

#endif // CHAMPIONSHIPRECORDWIDGET_H
