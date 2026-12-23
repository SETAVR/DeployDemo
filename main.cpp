#include "mainwindow.h"

#include <QApplication>
#include <QIcon>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("DeployDemo");
    app.setApplicationVersion("1.0.0");
    app.setWindowIcon(QIcon(":/icons/app.svg"));

    MainWindow window;
    window.show();
    return app.exec();
}
