#ifndef CHALLENGEMODE_H
#define CHALLENGEMODE_H

#include <QMainWindow>

namespace Ui {
class ChallengeMode;
}

class ChallengeMode : public QMainWindow
{
    Q_OBJECT

public:
    explicit ChallengeMode(QWidget *parent = nullptr);
    ~ChallengeMode();

private slots:
    void onChapterCompleted(int chapterNumber);

private:
    Ui::ChallengeMode *ui;
};

#endif // CHALLENGEMODE_H
