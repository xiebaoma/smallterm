#ifndef RECORDWIDGET_H
#define RECORDWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>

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

private:
    void setupUI();
    void setupConnections();

    QVBoxLayout *mainLayout;
    QLabel *titleLabel;
    QLabel *placeholderLabel;
    QPushButton *backButton;
};

#endif // RECORDWIDGET_H
