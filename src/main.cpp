#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Set application info
    QApplication::setApplicationName("Logic Circuit Simulator");
    QApplication::setApplicationVersion("1.0.0");
    QApplication::setOrganizationName("University Project");

    // Set style
    QApplication::setStyle("Fusion");

    MainWindow window;
    window.show();

    return app.exec();
}