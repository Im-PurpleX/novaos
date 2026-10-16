#ifndef TASKBAR_H
#define TASKBAR_H

#include <QWidget>

class Taskbar : public QWidget
{
    Q_OBJECT

public:
    explicit Taskbar(QWidget *parent = nullptr);
    ~Taskbar();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void setupUI();
};

#endif // TASKBAR_H