#ifndef WINDOWMANAGER_H
#define WINDOWMANAGER_H

#include <QWidget>
#include <QVector>

class AppWindow;

class WindowManager : public QWidget
{
    Q_OBJECT

public:
    explicit WindowManager(QWidget *parent = nullptr);
    ~WindowManager();

    // Add a window to be managed
    void addWindow(AppWindow *window);
    // Remove a window from management
    void removeWindow(AppWindow *window);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    QVector<AppWindow *> managedWindows;
    void arrangeWindows();
};

#endif // WINDOWMANAGER_H