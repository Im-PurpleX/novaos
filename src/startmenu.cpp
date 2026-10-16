#include "startmenu.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QGraphicsDropShadowEffect>
#include <QPropertyAnimation>
#include <QParallelAnimationGroup>
#include <QTimer>

StartMenu::StartMenu(QWidget *parent)
    : QWidget(parent)
    , isVisiblePopup(false)
{
    setupUI();

    // Initially hidden
    hide();

    // Set window flags for popup behavior
    setWindowFlags(Qt::Popup | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);

    // Set size
    setFixedWidth(250);
    setMaximumHeight(400);

    // Apply styling
    setStyleSheet(""
        "QWidget {"
        "   background-color: #2d2d30;"
        "   border-radius: 6px;"
        "}"
        "QLabel {"
        "   color: #ffffff;"
        "   padding: 8px;"
        "   border-bottom: 1px solid #3e3e42;"
        "}"
        "QPushButton {"
        "   text-align: left;"
        "   padding: 10px 12px;"
        "   border: none;"
        "   color: #cccccc;"
        "   background-color: transparent;"
        "   border-radius: 4px;"
        "}"
        "QPushButton:hover {"
        "   background-color: rgba(255, 255, 255, 0.1);"
        "}"
        "QPushButton:pressed {"
        "   background-color: rgba(255, 255, 255, 0.2);"
        "}"
        "QFrame {"
        "   background-color: #3e3e42;"
        "   max-height: 1px;"
        "}"
    );

    // Add drop shadow effect
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(20);
    shadow->setColor(QColor(0, 0, 0, 150));
    shadow->setOffset(0);
    setGraphicsEffect(shadow);
}

StartMenu::~StartMenu()
{
    // Qt will handle child object deletion
}

void StartMenu::setupUI()
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // Header
    QLabel *headerLabel = new QLabel("NovaOS", this);
    headerLabel->setStyleSheet("font-size: 14pt; font-weight: bold;");
    layout->addWidget(headerLabel);

    // Separator
    QFrame *separator = new QFrame(this);
    separator->setFrameShape(QFrame::HLine);
    separator->setFrameShadow(QFrame::Sunken);
    layout->addWidget(separator);

    // Menu items
    QPushButton *appsButton = new QPushButton("  Applications", this);
    appsButton->setIcon(QIcon::fromTheme("applications-system"));
    layout->addWidget(appsButton);

    QPushButton *documentsButton = new QPushButton("  Documents", this);
    documentsButton->setIcon(QIcon::fromTheme("folder-documents"));
    layout->addWidget(documentsButton);

    QPushButton *settingsButton = new QPushButton("  Settings", this);
    settingsButton->setIcon(QIcon::fromTheme("preferences-system"));
    layout->addWidget(settingsButton);

    QPushButton *powerButton = new QPushButton("  Power", this);
    powerButton->setIcon(QIcon::fromTheme("system-shutdown"));
    layout->addWidget(powerButton);

    layout->addStretch();
}

void StartMenu::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    isVisiblePopup = true;

    // Animate entrance (fade in)
    QPropertyAnimation *opacityAnim = new QPropertyAnimation(this, "windowOpacity");
    opacityAnim->setDuration(150);
    opacityAnim->setStartValue(0.0);
    opacityAnim->setEndValue(1.0);
    opacityAnim->start();
}

void StartMenu::hideEvent(QHideEvent *event)
{
    QWidget::hideEvent(event);
    isVisiblePopup = false;
}