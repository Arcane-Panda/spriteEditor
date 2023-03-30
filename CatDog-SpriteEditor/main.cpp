#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    // Pass in SpriteEditor class
    SpriteEditor e;
    QColorDialog colorDialog;
    colorDialog.setWindowFlags(Qt::Widget);
    MainWindow w (nullptr, &e);
    w.show();
    return a.exec();
}
