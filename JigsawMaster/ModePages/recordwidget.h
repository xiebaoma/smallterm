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

#endif // RECORDWIDGET_H
