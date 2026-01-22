#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w; //создание главного окна
    w.show(); //показ главного окна
    return a.exec();
}
