#ifndef GAMEMODEWIDGET_H
#define GAMEMODEWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>

class GameModeWidget : public QWidget
{
    Q_OBJECT

public:
    explicit GameModeWidget(QWidget *parent = nullptr);
    ~GameModeWidget();

signals:
    void freeModeRequested();
    void challengeModeRequested();
    void backToMainRequested();

private:
    void setupUI();
    void setupConnections();

private slots:
    void onFreeModeClicked();
    void onChallengeModeClicked();
    void onBackClicked();

private:
    QVBoxLayout *mainLayout;
    QLabel *titleLabel;
    QPushButton *freeModeButton;
    QPushButton *challengeModeButton;
    QPushButton *backButton;
};

#endif // GAMEMODEWIDGET_H
