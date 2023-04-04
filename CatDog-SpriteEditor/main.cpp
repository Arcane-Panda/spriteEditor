/* Alex Tokita, Andrew Hokanson, Austin Li, Jonah Thomas, and Lucas Zagal
 * CS3505 - A7 Sprite Editor Implementation
 * 5 April 2023
 */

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
