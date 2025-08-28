#ifndef PKMODEWIDGET_H
#define PKMODEWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>

    class PKModeWidget : public QWidget
{
    Q_OBJECT

public:
    explicit PKModeWidget(QWidget *parent = nullptr);
    ~PKModeWidget();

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

#endif // PKMODWIDGET_H
