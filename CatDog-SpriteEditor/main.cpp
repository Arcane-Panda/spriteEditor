#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    // Pass in SpriteEditor class
    SpriteEditor e;
    MainWindow w (nullptr, &e);
    w.show();
    return a.exec();
}
