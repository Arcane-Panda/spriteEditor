/* Alex Tokita, Andrew Hokanson, Austin Li, Jonah Thomas, and Lucas Zagal
 * CS3505 - A7 Sprite Editor Implementation
 * 5 April 2023
 *
 * Main class for sprite editor
 *
 * Code Style Review by: Jonah
 */

#include "mainwindow.h"

#include <QApplication>


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QColorDialog colorDialog;
    colorDialog.setWindowFlags(Qt::Widget);

    SpriteEditor e;
    MainWindow w (nullptr, &e);
    w.show();

    return a.exec();
}
