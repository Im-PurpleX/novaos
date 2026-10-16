#include "windowmanager.h"
#include "appwindow.h"

#include <QDebug>

WindowManager::WindowManager(QWidget *parent)
    : QWidget(parent)
{
    setAcceptDrops(true);
    setAutoFillBackground(true);
    QPalette palette = this->palette();
    palette.setColor(QPalette::Window, QColor(43, 43, 43)); // Dark background
    setPalette(palette);
}

WindowManager::~WindowManager()
{
    // Qt will handle child object deletion
}

void WindowManager::addWindow(AppWindow *window)
{
    if (!managedWindows.contains(window)) {
        managedWindows.append(window);
        window->setParent(this);
        arrangeWindows();
    }
}

void WindowManager::removeWindow(AppWindow *window)
{
    if (managedWindows.contains(window)) {
        managedWindows.removeOne(window);
        arrangeWindows();
    }
}

void WindowManager::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    arrangeWindows();
}

void WindowManager::arrangeWindows()
{
    // Simple cascading arrangement for now
    int x = 20;
    int y = 20;
    int offset = 30;

    for (AppWindow *window : managedWindows) {
        if (window && window->isVisible()) {
            window->move(x, y);
            x += offset;
            y += offset;

            // Reset position if we go too far
            if (x > width() - 200) {
                x = 20;
            }
            if (y > height() - 200) {
                y = 20;
            }
        }
    }
}