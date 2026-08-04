#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    qRegisterMetaType<data_value>("data_value");
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
