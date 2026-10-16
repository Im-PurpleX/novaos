#include "taskbar.h"

#include <QPainter>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QDateTime>
#include <QTimer>

Taskbar::Taskbar(QWidget *parent)
    : QWidget(parent)
{
    setupUI();

    // Set fixed height for taskbar
    setFixedHeight(40);

    // Set taskbar appearance
    setStyleSheet(""
        "QWidget {"
        "   background-color: #2d2d30;"
        "   border-top: 1px solid #3e3e42;"
        "}"
        "QLabel {"
        "   color: #cccccc;"
        "   font-size: 10pt;"
        "}"
        "QPushButton {"
        "   background-color: transparent;"
        "   border: none;"
        "   color: #cccccc;"
        "   padding: 5px;"
        "   border-radius: 3px;"
        "}"
        "QPushButton:hover {"
        "   background-color: rgba(255, 255, 255, 0.1);"
        "}"
        "QPushButton:pressed {"
        "   background-color: rgba(255, 255, 255, 0.2);"
        "}"
    );

    // Setup timer to update clock
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [this]() {
        // Find the clock label and update it
        QLabel *clockLabel = findChild<QLabel*>("clockLabel");
        if (clockLabel) {
            clockLabel->setText(QDateTime::currentDateTime().toString("hh:mm"));
        }
    });
    timer->start(1000); // Update every second
}

Taskbar::~Taskbar()
{
    // Qt will handle child object deletion
}

void Taskbar::setupUI()
{
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setContentsMargins(10, 0, 10, 0);
    layout->setSpacing(10);

    // Start menu button
    QPushButton *startButton = new QPushButton("Nova", this);
    startButton->setToolTip("Start Menu");
    layout->addWidget(startButton);

    // Spacer to push system tray to the right
    layout->addStretch();

    // System tray items
    QLabel *clockLabel = new QLabel(this);
    clockLabel->setObjectName("clockLabel");
    clockLabel->setText(QDateTime::currentDateTime().toString("hh:mm"));
    layout->addWidget(clockLabel);

    // Add some placeholder system tray icons
    QPushButton *volumeButton = new QPushButton("🔊", this);
    volumeButton->setToolTip("Volume");
    layout->addWidget(volumeButton);

    QPushButton *networkButton = new QPushButton("📶", this);
    networkButton->setToolTip("Network");
    layout->addWidget(networkButton);

    QPushButton *batteryButton = new QPushButton("🔋", this);
    batteryButton->setToolTip("Battery");
    layout->addWidget(batteryButton);
}

void Taskbar::paintEvent(QPaintEvent *event)
{
    QWidget::paintEvent(event);
    // Additional custom painting can go here if needed
}