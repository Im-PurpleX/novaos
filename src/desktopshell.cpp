#include "desktopshell.h"
#include "windowmanager.h"
#include "taskbar.h"
#include "startmenu.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QFrame>
#include <QPoint>

DesktopShell::DesktopShell(QWidget *parent)
    : QMainWindow(parent)
    , windowManager(new WindowManager(this))
    , taskbar(new Taskbar(this))
    , startMenu(new StartMenu(this))
    , centralWidget(new QWidget(this))
{
    // Set window properties
    setWindowTitle("NovaOS");
    resize(1024, 768);
    setMinimumSize(800, 600);

    // Set central widget
    setCentralWidget(centralWidget);

    // Create main layout
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // Add window manager (takes most of the space)
    mainLayout->addWidget(windowManager, 1);

    // Add taskbar at the bottom
    mainLayout->addWidget(taskbar);

    // Connect taskbar start button to show start menu
    QPushButton *startButton = taskbar->findChild<QPushButton*>(QString());
    if (startButton && startButton->text() == "Nova") {
        connect(startButton, &QPushButton::clicked, this, &DesktopShell::toggleStartMenu);
    }

    // Create a test window to demonstrate functionality
    AppWindow *testWindow = new AppWindow("NovaOS Test Window", this);
    testWindow->resize(400, 300);
    windowManager->addWindow(testWindow);

    // Set dark theme-like appearance
    setStyleSheet(""
        "QMainWindow {"
        "   background-color: #2b2b2b;"
        "}"
        "QLabel {"
        "   color: #ffffff;"
        "}"
    );
}

DesktopShell::~DesktopShell()
{
    // Qt will handle child object deletion
}

void DesktopShell::toggleStartMenu()
{
    if (startMenu->isVisible()) {
        startMenu->hide();
    } else {
        // Position the start menu above the start button
        QPushButton *startButton = taskbar->findChild<QPushButton*>(QString());
        if (startButton) {
            QPoint buttonPos = startButton->mapToGlobal(QPoint(0, startButton->height()));
            startMenu->move(buttonPos.x(), buttonPos.y() - startMenu->height());
        } else {
            // Fallback position
            startMenu->move(0, height() - startMenu->height());
        }
        startMenu->show();
        startMenu->raise();
        startMenu->activateWindow();
    }
}