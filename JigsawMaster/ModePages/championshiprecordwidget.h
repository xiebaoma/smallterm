#ifndef CHAMPIONSHIPRECORDWIDGET_H
#define CHAMPIONSHIPRECORDWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QTableWidget>
#include <QSqlDatabase>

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

private:
    void setupUI();
    void setupConnections();
    QVBoxLayout *mainLayout;
    QLabel *titleLabel;
    QLabel *placeholderLabel;
    QPushButton *backButton;
    void loadTopRecords(const QString &difficulty);
    QComboBox *difficultyComboBox;
    QTableWidget *recordsTable;
    QSqlDatabase db;
    bool initDatabase();
};

#endif // CHAMPIONSHIPRECORDWIDGET_H
