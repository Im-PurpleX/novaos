#ifndef DESKTOPSHELL_H
#define DESKTOPSHELL_H

#include <QMainWindow>
#include <QWidget>

class WindowManager;
class Taskbar;
class StartMenu;
class AppWindow;

class DesktopShell : public QMainWindow
{
    Q_OBJECT

public:
    explicit DesktopShell(QWidget *parent = nullptr);
    ~DesktopShell();

private slots:
    void toggleStartMenu();

private:
    WindowManager *windowManager;
    Taskbar *taskbar;
    StartMenu *startMenu;
    QWidget *centralWidget;
};

#endif // DESKTOPSHELL_H