#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    qputenv("QT_MULTIMEDIA_PREFERRED_PLUGINS", "gstreamer");
    qRegisterMetaType<data_value>("data_value");

    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
