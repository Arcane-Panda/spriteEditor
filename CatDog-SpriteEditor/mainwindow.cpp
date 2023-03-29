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
    ui->onionLayer->setAttribute(Qt::WA_TransparentForMouseEvents);
    ui->onionLayer->hide();

    connect(e, &SpriteEditor::updateMainCanvas, this, &MainWindow::redrawMainCanvas);
    connect(ui->canvas, &Canvas::canvasClicked, e, &SpriteEditor::setColorOfPixel);

    // Button Connections
    connect(ui->brushButton, &QPushButton::clicked, e, &SpriteEditor::brushMode);
    connect(ui->eraserButton, &QPushButton::clicked, e, &SpriteEditor::eraserMode);

    // Checkbox Connections
    connect(ui->onionBox, &QCheckBox::clicked, this, &MainWindow::toggleOnionLayer);
}

MainWindow::~MainWindow()
{
    delete ui;
}

/**
 * @brief redrawMainCanvas Draws an image on the main canvas
 * @param img The image to be drawn
 */
void MainWindow::redrawMainCanvas(QImage* img)
{
    ui->canvas->setPixmap(QPixmap::fromImage(*img));
}

/**
 * @brief redrawMainCanvas Draws an image on the main canvas with a background layer
 * @param img The image to be drawn
 * @param onion The background layer image to be drawn
 */
//void MainWindow::redrawMainCanvas(QImage* img, QImage* onion)
//{
//    ui->canvas->setPixmap(QPixmap::fromImage(*img));
//    // onionLayer should have a lower alpha
//    ui->onionLayer->setPixmap(QPixmap::fromImage(*onion));
//}

/**
 * @brief redrawPreviewCanvas Draws an image in the preview window
 * @param img The image to be drawn
 */
void MainWindow::redrawPreviewCanvas(QImage* img)
{
    ui->previewCanvas->setPixmap(QPixmap::fromImage(*img));
}

/**
 * @brief toggleOnionLayer Show/Hide the onion layer
 * @param enabled
 */
void MainWindow::toggleOnionLayer(bool enabled)
{
    if (enabled)
    {
        ui->onionLayer->show();
    }
    else
    {
        ui->onionLayer->hide();
    }
}

/**
 * @brief addFrame Adds a frame to the frame dropdown
 */
void MainWindow::addFrame()
{
    // Add the new frame
    ui->frameDropdown->addItem(QString("Frame ") +  QString::number(ui->frameDropdown->currentIndex() + 1));

    // Rename all subsequent frames numerically
    int currPos = ui->frameDropdown->currentIndex();
    for(int i = currPos; i < ui->frameDropdown->count(); i++) {
         ui->frameDropdown->setItemText(i, QString("Frame ") + QString::number(i));
    }
}

/**
 * @brief removeFrame Removes the current frame the user is on
 */
void MainWindow::removeFrame()
{
    // Remove the current frame
    ui->frameDropdown->removeItem(ui->frameDropdown->currentIndex());

    // Rename all subsequent frames numerically
    int currPos = ui->frameDropdown->currentIndex() + 1;
    for(int i = currPos; i < ui->frameDropdown->count(); i++) {
        ui->frameDropdown->setItemText(i, QString("Frame ") + QString::number(i));
    }
}
