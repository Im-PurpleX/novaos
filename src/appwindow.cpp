#include "appwindow.h"

#include <QMouseEvent>
#include <QDebug>

AppWindow::AppWindow(const QString &title, QWidget *parent)
    : QFrame(parent)
    , titleLabel(new QLabel(title, this))
    , closeButton(new QPushButton("×", this))
    , maximizeButton(new QPushButton("□", this))
    , minimizeButton(new QPushButton("−", this))
    , contentLabel(new QLabel("Application Content Area", this))
    , dragPosition()
    , isMaximized(false)
{
    // Set frame properties
    setFrameShape(QFrame::Box);
    setLineWidth(2);
    setMinimumSize(200, 150);
    resize(400, 300);

    // Set window-like appearance
    setStyleSheet(""
        "QFrame {"
        "   background-color: #3c3f41;"
        "   border: 2px solid #565656;"
        "   border-radius: 4px;"
        "}"
        "QLabel {"
        "   color: #ffffff;"
        "}"
        "QPushButton {"
        "   background-color: transparent;"
        "   border: none;"
        "   color: #ffffff;"
        "   font-weight: bold;"
        "   padding: 2px;"
        "}"
        "QPushButton:hover {"
        "   background-color: rgba(255, 255, 255, 0.1);"
        "   border-radius: 2px;"
        "}"
    );

    // Create title bar layout
    QHBoxLayout *titleBarLayout = new QHBoxLayout();
    titleBarLayout->addWidget(titleLabel);
    titleBarLayout->addStretch();
    titleBarLayout->addWidget(minimizeButton);
    titleBarLayout->addWidget(maximizeButton);
    titleBarLayout->addWidget(closeButton);
    titleBarLayout->setContentsMargins(5, 5, 5, 5);

    // Create main layout
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(titleBarLayout);
    mainLayout->addWidget(contentLabel);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // Connect buttons
    connect(closeButton, &QPushButton::clicked, this, &QWidget::close);
    connect(maximizeButton, &QPushButton::clicked, this, [this]() {
        if (isMaximized) {
            showNormal();
            maximizeButton->setText("□");
        } else {
            normalGeometry = geometry();
            showMaximized();
            maximizeButton->setText("❐");
        }
        isMaximized = !isMaximized;
    });
    connect(minimizeButton, &QPushButton::clicked, this, &QWidget::showMinimized);
}

AppWindow::~AppWindow()
{
    // Qt will handle child object deletion
}

void AppWindow::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        dragPosition = event->globalPos() - frameGeometry().topLeft();
        event->accept();
    }
}

void AppWindow::mouseMoveEvent(QMouseEvent *event)
{
    if (event->buttons() & Qt::LeftButton) {
        move(event->globalPos() - dragPosition);
        event->accept();
    }
}