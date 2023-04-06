/* Alex Tokita, Andrew Hokanson, Austin Li, Jonah Thomas, and Lucas Zagal
 * CS3505 - A7 Sprite Editor Implementation
 * 5 April 2023
 *
 * Code Style Review by: Austin and Lucas
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "spriteeditor.h"
#include <string>
#include <vector>
#include <iostream>
#include <QColorDialog>
#include <QFileDialog>
#include <QMessageBox>
#include <QInputDialog>

using std::vector;
using std::string;
using std::cout;
using std::endl;

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr, SpriteEditor* e = nullptr);
    ~MainWindow();

signals:
    // File menu
    void newButtonPressed();
    void openButtonPressed();
    void saveButtonPressed();

    // Brush functions
    void brushMode();
    void eraserMode();
    void mPenMode(); // Mirror pen mode
    void updateColor(QColor);

    // Animation preview/main window animation functions
    void speedChange(); // Change the speed of the animation (0-60 fps)
    void displayAnimMode(); // Display the animation on the main canvas instead of just the preview window
    void onionMode(); // When the onion mode is activated, use the overloaded redrawMainCanvas method

    // When the user selects a new frame from the dropdown, this signal emits which one was selected
    void changeFrame(int index);

    //Saving and loading signals
    void saveToFile(QString filename);
    void openFromFile(QString filename);

    void sizeSelected(int);
    void setDrawingMode(bool);

public slots:
    void redrawOnion(QPixmap* imgMap);
    void redrawMainCanvas(QImage* img);
    void redrawPreviewCanvas(QImage* img);
    void updateFrameDropdown(int numFrames, int index);
    void removeFrame(int newIndex);
    void addFrame(QString);
    void toggleOnionLayer(bool);
    void openColorDialog();
    void updateFpsLabel(int);
    void saveFile();
    void openFile();
    void openSizeDialog();
    void brushDown();
    void eraserDown();
    void mirrorDown();
    void updateSizeLabel(QString);
    void toggleCanvasPreview();

private:
    Ui::MainWindow *ui;
    vector<string> frames;
    void clearButtonDown();
};
#endif // MAINWINDOW_H
