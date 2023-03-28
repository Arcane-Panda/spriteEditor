/* Alex Tokita, Andrew Hokanson, Austin Li, Jonah Thomas, and Lucas Zagal
 * CS3505 - A7 Sprite Editor Implementation
 * 5 April 2023
 */
//Test push

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "QPixmap"

MainWindow::MainWindow(QWidget *parent, SpriteEditor* e)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , frames()
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

/**
 * @brief redrawMainCanvas Draws an image on the main canvas
 * @param img The image to be drawn
 */
void redrawMainCanvas(QImage* img)
{
    ui->canvas->setPixMap(QPixmap::fromImage(*img));
}

/**
 * @brief redrawMainCanvas Draws an image on the main canvas with a background layer
 * @param img The image to be drawn
 * @param onion The background layer image to be drawn
 */
void redrawMainCanvas(QImage* img, QImage* onion)
{
    ui->canvas->setPixMap(QPixmap::fromImage(*img));
    // onionLayer should have a lower alpha
    ui->onionLayer->setPixMap(QPixmap::fromImage(*onion));
}

/**
 * @brief redrawPreviewCanvas Draws an image in the preview window
 * @param img The image to be drawn
 */
void redrawPreviewCanvas(QImage* img)
{
    ui->previewCanvas->setPixMap(QPixmap::fromImage(*img));
}

/**
 * @brief addFrame Adds a frame to the frame dropdown
 */
void addFrame()
{
    // Add the new frame
    ui->frameDropdown->insert("");

    // Rename all subsequent frames numerically
    int currPos = ui->frameDropdown->currentIndex;
    for(int i = currPos; i < ui->frameDropdown->count; i++) {
        ui->frameDropdown->Items[i]="Frame " + std::to_string(i);
    }
}

/**
 * @brief removeFrame Removes the current frame the user is on
 */
void removeFrame()
{
    // Remove the current frame
    ui->frameDropdown->removeItem(ui->frameDropdown->currentIndex);

    // Rename all subsequent frames numerically
    int currPos = ui->frameDropdown->currentIndex + 1;
    for(int i = currPos; i < ui->frameDropdown->count; i++) {
        ui->frameDropdown->Items[i]="Frame " + std::to_string(i);
    }
}
