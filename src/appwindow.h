#ifndef APPWINDOW_H
#define APPWINDOW_H

#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>

class AppWindow : public QFrame
{
    Q_OBJECT

public:
    explicit AppWindow(const QString &title = "Application", QWidget *parent = nullptr);
    ~AppWindow();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;

private:
    QLabel *titleLabel;
    QPushButton *closeButton;
    QPushButton *maximizeButton;
    QPushButton *minimizeButton;
    QLabel *contentLabel;
    QPoint dragPosition;
    bool isMaximized;
    QRect normalGeometry;
};

#endif // APPWINDOW_H