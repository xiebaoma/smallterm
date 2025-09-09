// recordwidget.h
#ifndef RECORDWIDGET_H
#define RECORDWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QTableWidget>
#include <QSqlDatabase>

class RecordWidget : public QWidget
{
    Q_OBJECT

public:
    explicit RecordWidget(QWidget *parent = nullptr);
    ~RecordWidget();

signals:
    void backToMainRequested();

private slots:
    void onBackClicked();
    void onDifficultyChanged(const QString &difficulty);

private:
    void setupUI();
    void setupConnections();
    void loadTopRecords(const QString &difficulty);

    QVBoxLayout *mainLayout;
    QLabel *titleLabel;
    QComboBox *difficultyComboBox;
    QTableWidget *recordsTable;
    QPushButton *backButton;
    QSqlDatabase db;
    bool initDatabase();
};

#endif // RECORDWIDGET_H
