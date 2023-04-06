/* Alex Tokita, Andrew Hokanson, Austin Li, Jonah Thomas, and Lucas Zagal
 * CS3505 - A7 Sprite Editor Implementation
 * 5 April 2023
 *
 * This is the view class for the sprite editor and it handles all user interaction processing and display
 *
 * Code Style Review by: Lucas and Austin and Jonah
 */

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "QPixmap"

/**
 * @brief MainWindow Constructor for the main window: sets up ui,
 * establishes connections between the given model and this view/controller.
 */
MainWindow::MainWindow(QWidget *parent, SpriteEditor* model)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , frames()
{
    // Misc UI setup
    ui->setupUi(this);
    ui->onionLayer->setAttribute(Qt::WA_TransparentForMouseEvents);
    ui->onionLayer->hide();
    ui->frameDropdown->addItem(QString("Frame 1"));
    QString colorString = QString("background-color: %1").arg(model->getCurrentColor().name());
    ui->colorChangeButton->setStyleSheet(colorString);
    brushDown();

    QImage borderImage(":/images/CanvasBorder.png");
    ui->border->setPixmap(QPixmap::fromImage(borderImage).scaled(528,528,Qt::KeepAspectRatio));
    ui->border->setAttribute(Qt::WA_TransparentForMouseEvents);
    ui->border->lower();

    QImage logoImage(":/images/catDogLogo.png");
    logoImage = logoImage.scaled(150,150,Qt::KeepAspectRatio);
    ui->logo->setPixmap(QPixmap::fromImage(logoImage));

    // Button Connections
    connect(ui->brushButton, &QPushButton::clicked, model, &SpriteEditor::brushMode);
    connect(ui->eraserButton, &QPushButton::clicked, model, &SpriteEditor::eraserMode);
    connect(ui->mirrorPenButton, &QPushButton::clicked, model, &SpriteEditor::mirrorMode);
    connect(ui->addFrameButton, &QPushButton::clicked, model, &SpriteEditor::createNewFrame);
    connect(ui->removeFrameButton, &QPushButton::clicked, model, &SpriteEditor::deleteFrame);
    connect(ui->duplicateFrameButton, &QPushButton::clicked, model, &SpriteEditor::duplicateFrame);
    connect(ui->colorChangeButton, &QPushButton::clicked, this, &MainWindow::openColorDialog);
    connect(ui->actionSave_2, &QAction::triggered, this, &MainWindow::saveFile);
    connect(ui->actionOpen, &QAction::triggered, this, &MainWindow::openFile);
    connect(ui->actionNew, &QAction::triggered, this, &MainWindow::openSizeDialog);
    connect(this, &MainWindow::sizeSelected, model, &SpriteEditor::newSprite);
    connect(ui->brushButton, &QPushButton::clicked, this, &MainWindow::brushDown);
    connect(ui->eraserButton, &QPushButton::clicked, this, &MainWindow::eraserDown);
    connect(ui->mirrorPenButton, &QPushButton::clicked, this, &MainWindow::mirrorDown);
    connect(ui->previewCanvasBox, &QCheckBox::stateChanged, this, &MainWindow::toggleCanvasPreview);

    // Other UI component Connections
    connect(ui->onionBox, &QCheckBox::clicked, this, &MainWindow::toggleOnionLayer);
    connect(ui->frameDropdown, &QComboBox::currentIndexChanged, model, &SpriteEditor::frameChanged);
    connect(ui->fpsSlider, &QSlider::valueChanged, model, &SpriteEditor::updateFps);
    connect(ui->fpsSlider, &QSlider::valueChanged, this, &MainWindow::updateFpsLabel);
    connect(model, &SpriteEditor::updateMainCanvas, this, &MainWindow::redrawMainCanvas);
    connect(ui->canvas, &Canvas::canvasClicked, model, &SpriteEditor::setColorOfPixel);
    connect(this, &MainWindow::updateColor, model, &SpriteEditor::updateColor);
    connect(model, &SpriteEditor::updatePreview, this, &MainWindow::redrawPreviewCanvas);
    connect(model, &SpriteEditor::updateOnion, this, &MainWindow::redrawOnion);
    connect(model, &SpriteEditor::updateFrameList, this, &MainWindow::updateFrameDropdown);
    connect(model, &SpriteEditor::addFrameToList, this, &MainWindow::addFrame);
    connect(model, &SpriteEditor::removeFrameFromList, this, &MainWindow::removeFrame);
    connect(model, &SpriteEditor::newSizeLabel, this, &MainWindow::updateSizeLabel);

    //Saving and loading connections
    connect(this, &MainWindow::saveToFile, model, &SpriteEditor::save);
    connect(this, &MainWindow::openFromFile, model, &SpriteEditor::load);
    connect(this, &MainWindow::setDrawingMode, model, &SpriteEditor::setDrawingMode);

    // prompt user for canvas size
    openSizeDialog();
}

/**
 * @brief ~MainWindow Destructor
 */
MainWindow::~MainWindow()
{
    delete ui;
}

/**
 * @brief brushDown Darkens the "Brush" button to signify that it is selected
 */
void MainWindow::brushDown()
{
    clearButtonDown();
    ui->brushButton->setStyleSheet( QString("QPushButton {background-color: rgb(128,128,128);}"));
}


/**
 * @brief eraserDown Darkens the "Eraser" button to signify that it is selected
 */
void MainWindow::eraserDown()
{
    clearButtonDown();
    ui->eraserButton->setStyleSheet( QString("QPushButton {background-color: rgb(128,128,128);}"));
}

/**
 * @brief mirrorDown Darkens the "Mirror Pen" button to signify that it is selected
 */
void MainWindow::mirrorDown()
{
    clearButtonDown();
    ui->mirrorPenButton->setStyleSheet( QString("QPushButton {background-color: rgb(128,128,128);}"));
}

/**
 * @brief clearButtonDown Unclears all 3 tool buttons
 */
void MainWindow::clearButtonDown()
{
    ui->brushButton->setStyleSheet( QString("QPushButton {background-color: rgb(220,220,220);}"));
    ui->eraserButton->setStyleSheet( QString("QPushButton {background-color: rgb(220,220,220);}"));
    ui->mirrorPenButton->setStyleSheet( QString("QPushButton {background-color: rgb(220,220,220);}"));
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
 * @brief MainWindow::redrawOnion Updates the image of the onion frame layer label
 * @param img The image to be drawn
 */
void MainWindow::redrawOnion(QPixmap* imgMap)
{
    ui->onionLayer->setPixmap(*imgMap);
}

/**
 * @brief redrawPreviewCanvas Draws an image in the preview window
 * @param img The image to be drawn
 */
void MainWindow::redrawPreviewCanvas(QImage* img)
{
    QImage scaledImg;
    if(ui->actualSizeCheckBox->isChecked())
    {
        scaledImg = *img;
    } else
    {
        scaledImg = img->scaled(120,120,Qt::KeepAspectRatio);
    }
    ui->previewCanvas->setPixmap(QPixmap::fromImage(scaledImg));

    if(ui->previewCanvasBox->isChecked())
    {
        ui->canvas->setPixmap(QPixmap::fromImage(img->scaled(512,512, Qt::KeepAspectRatio)));
    }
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
 * @brief MainWindow::updateFrameDropdown Renames the frame dropdown elements correctly when a frame is added or removed
 * @param numFrames The number of frames in the frames vector
 * @param index The current frame we are on
 */
void MainWindow::updateFrameDropdown(int numFrames, int index)
{
    ui->frameDropdown->clear();
    for(int frame = 1; frame <= numFrames; frame++)
        ui->frameDropdown->addItem(QString("Frame ") + QString::number(frame));
    ui->frameDropdown->setCurrentIndex(index);

}

/**
 * @brief addFrame Adds a frame to the frame dropdown
 */
void MainWindow::addFrame(QString frameName)
{
    // Add the new frame
    ui->frameDropdown->addItem(frameName);
    ui->frameDropdown->setCurrentIndex(ui->frameDropdown->currentIndex() + 1);
}

/**
 * @brief removeFrame Removes the current frame the user is on
 */
void MainWindow::removeFrame(int newIndex)
{
    // Remove the current frame
    ui->frameDropdown->removeItem(ui->frameDropdown->count() - 1);

    ui->frameDropdown->setCurrentIndex(newIndex);
}


/**
 * @brief openColorDialog Opens the color dialog box,
 */
void MainWindow::openColorDialog()
{
    QColor newColor = QColorDialog::getColor(ui->colorChangeButton->palette().button().color(), this, QString("Choose your color:"), QColorDialog::ShowAlphaChannel);
    if(newColor.isValid())
    {
        emit updateColor(newColor);
        QString colorString = QString("background-color: %1").arg(newColor.name());
        ui->colorChangeButton->setStyleSheet(colorString);    
    }
}

/**
 * @brief MainWindow::updateFpsLabel Updates the FPS number
 * @param fps
 */
void MainWindow::updateFpsLabel(int fps)
{
    ui->fpsLabel->setText(QString::number(fps) + QString(" fps"));
}

/**
 * @brief MainWindow::saveFile Opens up the file explorer and allows the user to save a file to their system
 */
void MainWindow::saveFile()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Save File", "", "JSON Files (*.ssp)");
    emit saveToFile(fileName);
}

/**
 * @brief MainWindow::openFile Opens up the file explorer and allows the user to open a .json file
 */
void MainWindow::openFile()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Open File", "",  "JSON Files (*.ssp)");
    emit openFromFile(fileName);
}

/**
 * @brief MainWindow::openSizeDialog Opens an input dialog to set the size of the sprites
 */
void MainWindow::openSizeDialog()
{
    QStringList sizeOptions;
    sizeOptions << "8x8" << "16x16" << "32x32" << "64x64";
    QString selectedSize = QInputDialog::getItem(nullptr, "Select a size", "Select the sprite size", sizeOptions);
    if(selectedSize == "8x8")
        emit sizeSelected(8);
    else if (selectedSize == "16x16")
        emit sizeSelected(16);
    else if (selectedSize == "32x32")
        emit sizeSelected(32);
    else if (selectedSize == "64x64")
        emit sizeSelected(64);
}

/**
 * @brief MainWindow::updateSizeLabel Sets the size label next to the canvas to a designated QString
 * @param label The text to be displayed
 */
void MainWindow::updateSizeLabel(QString label)
{
    ui->sizeLabel->setText(label);
}

/**
 * @brief toggleCanvasPreview Toggles displaying the animation on the large drawing canvas
 */
void MainWindow::toggleCanvasPreview()
{

    if(ui->previewCanvasBox->isChecked())
    {
        //Disables all the ui for drawing/modifying frames
        ui->addFrameButton->setDisabled(true);
        ui->duplicateFrameButton->setDisabled(true);
        ui->removeFrameButton->setDisabled(true);
        ui->frameDropdown->setDisabled(true);
        ui->onionBox->setCheckState(Qt::Unchecked);
        ui->onionBox->setDisabled(true);
        toggleOnionLayer(false);
        emit setDrawingMode(false);
    }
    else
    {
        //reenables all the ui for drawing/modifying frames
        ui->addFrameButton->setEnabled(true);
        ui->duplicateFrameButton->setEnabled(true);
        ui->removeFrameButton->setEnabled(true);
        ui->frameDropdown->setEnabled(true);
        ui->onionBox->setDisabled(false);
        emit setDrawingMode(true);
    }
}



