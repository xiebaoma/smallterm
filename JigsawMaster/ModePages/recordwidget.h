#ifndef RECORDWIDGET_H
#define RECORDWIDGET_H

#include <QWidget>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include "freedomrecordwidget.h"
#include "championshiprecordwidget.h"

class RecordWidget : public QWidget
{
    Q_OBJECT

public:
    explicit RecordWidget(QWidget *parent = nullptr);
    ~RecordWidget();

signals:
    void backToMainRequested();

private slots:
    void showFreedomRecords();
    void showChampionshipRecords();
    void onBackToRecordMenu();

private:
    void setupUI();

    QStackedWidget *internalStackedWidget;
    QWidget *menuPage;
    FreedomRecordWidget *freedomWidget;
    ChampionshipRecordWidget *championshipWidget;
};

#endif // RECORDWIDGET_H
