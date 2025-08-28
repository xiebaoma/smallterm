#include "pkmodewidget.h"
#include <QFontDatabase>
#include <QMessageBox>

PKModeWidget::PKModeWidget(QWidget *parent)
    : QWidget(parent)
    , mainLayout(nullptr)
    , titleLabel(nullptr)
    , placeholderLabel(nullptr)
    , backButton(nullptr)
{
    setupUI();
    setupConnections();
}

PKModeWidget::~PKModeWidget()
{
}

void PKModeWidget::setupUI()
{
    mainLayout = new QVBoxLayout(this);

    // Set up title with decorative font
    QString fontFamily = "Monotype Corsiva";
    QFontDatabase database;
    int fontId = QFontDatabase().addApplicationFont("://fonts/fonts/GreatVibes-Regular.ttf");
    if (fontId != -1) {
        fontFamily = QFontDatabase().applicationFontFamilies(fontId).at(0);
    } else if (!database.families().contains("Monotype Corsiva")) {
        fontFamily = "Segoe Script";
        QMessageBox::warning(this, "Font Warning", "Great Vibes and Monotype Corsiva not found, using Segoe Script");
    }

    titleLabel = new QLabel("对战模式", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("QLabel { "
                              "font-family: '" + fontFamily + "'; "
                                             "font-size: 36px; font-weight: bold; "
                                             "color: #2c3e50; margin: 20px 0px; "
                                             "background: qlineargradient(x1:0, y1:0, x2:1, y2:1, "
                                             "stop:0 #4dabf7, stop:0.5 #339af0, stop:1 #1E90FF); "
                                             "border-radius: 10px; padding: 10px; }");

    placeholderLabel = new QLabel("对战模式功能将在后续版本中实现！", this);
    placeholderLabel->setAlignment(Qt::AlignCenter);
    placeholderLabel->setStyleSheet("QLabel { font-size: 18px; color: #7f8c8d; }");

    backButton = new QPushButton("返回", this);
    backButton->setMinimumSize(200, 50);
    backButton->setStyleSheet("QPushButton { "
                              "font-size: 18px; background-color: #e74c3c; color: white; "
                              "border: none; border-radius: 8px; padding: 10px 20px; } "
                              "QPushButton:hover { background-color: #c0392b; } "
                              "QPushButton:pressed { background-color: #a93226; }");

    mainLayout->addStretch();
    mainLayout->addWidget(titleLabel);
    mainLayout->addSpacing(50);
    mainLayout->addWidget(placeholderLabel);
    mainLayout->addSpacing(50);
    mainLayout->addWidget(backButton);
    mainLayout->addStretch();

    setLayout(mainLayout);
}

void PKModeWidget::setupConnections()
{
    connect(backButton, &QPushButton::clicked, this, &PKModeWidget::onBackClicked);
}

void PKModeWidget::onBackClicked()
{
    emit backToMainRequested();
}
