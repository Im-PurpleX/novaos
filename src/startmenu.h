#ifndef STARTMENU_H
#define STARTMENU_H

#include <QWidget>

class StartMenu : public QWidget
{
    Q_OBJECT

public:
    explicit StartMenu(QWidget *parent = nullptr);
    ~StartMenu();

protected:
    void showEvent(QShowEvent *event) override;
    void hideEvent(QHideEvent *event) override;

private:
    void setupUI();
    bool isVisiblePopup;
};

#endif // STARTMENU_H