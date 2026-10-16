#include <QApplication>
#include <QDebug>
#include "desktopshell.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("NovaOS");
    app.setApplicationVersion("0.1.0-beta");

    DesktopShell shell;
    shell.show();

    return app.exec();
}