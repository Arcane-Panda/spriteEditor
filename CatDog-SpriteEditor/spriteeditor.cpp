/* Alex Tokita, Andrew Hokanson, Austin Li, Jonah Thomas, and Lucas Zagal
 * CS3505 - A7 Sprite Editor Implementation
 * 5 April 2023
 *
 * This is the model class for the SpriteEditor and it handles the backing information
 * behind the sprite and the tools to edit it.
 *
 * Code Style Review by: Andrew
 */

#include "spriteeditor.h"

/**
 * @brief SpriteEditor::SpriteEditor Constructor for a SpriteEditor object
 */
SpriteEditor::SpriteEditor()
{
    //set up initial values
    fps = 1;
    frames = vector<QImage>();
    currColor= QColor(116, 175, 252, 255);
    allowDrawing = true;

    //create new sprite
    newSprite(32);

    //begin the animation loop at the specified fps
    QTimer::singleShot(1000/fps, Qt::TimerType::PreciseTimer, this, &SpriteEditor::advancePreview);
}

/**
 * @brief SpriteEditor::save Saves the data of the SpriteEditor object using Json-encoded PNGs
 * @param filename The filename to save to
 */
void SpriteEditor::save(QString filename)
{
    QJsonObject spriteObject;     //to store the entire SpriteEditor object
    QJsonArray serializedFrames;    //to store the serialized frames

    //Go through each frame in the SpriteEditor object
    for(int i = 0; i < (int) frames.size(); i++)
    {
        QJsonObject serializedFrame;

        //Go through each row in the frame
        QJsonArray rows;
        for(int row = 0; row < height; row ++)
        {
            //Go through each pixel in the row
            QJsonArray pixel;
            for(int col = 0; col < width; col++)
            {
                //Set the color of this frame using the deserialized color values
                QColor color(frames[i].pixelColor(col, row));
                pixel.append(QJsonArray{color.red(), color.green(), color.blue(), color.alpha()});
            }
             rows.append(pixel);
        }
        //Attach a name to each frame and add it to the serialized frames QJsonArray
        serializedFrame = {{"frame" + QString::number(i), rows}};
        serializedFrames.append(serializedFrame);
    }

    //serialize the fields
    spriteObject["width"] = width;
    spriteObject["height"] = height;
    spriteObject["numberOfFrames"] = (int) frames.size();
    spriteObject["frames"] = serializedFrames;

    //make and write to the file
    QJsonDocument spriteDoc(spriteObject);
    QFile spriteFile(filename);
    if (spriteFile.open(QIODevice::WriteOnly))
    {
       spriteFile.write(spriteDoc.toJson());
       spriteFile.close();
    }
}

/**
 * @brief SpriteEditor::load Loads an instance of a SpriteEditor object using JSON deserialization.
 * @param filename The filename to save to
 */
void SpriteEditor::load(QString filename)
{
    vector<QImage> loadedFrames;    //To hold the deseralized frames

    //Read from the file
    QFile file(filename);
    if(file.open(QIODevice::ReadOnly))
    {
        QByteArray spriteData = file.readAll();
        QJsonDocument spriteDoc = QJsonDocument::fromJson(spriteData);

        // Capture the height and width to create images of correct dimensions
        width = spriteDoc["width"].toInt();
        height = spriteDoc["height"].toInt();

        // Deserialize the frames
        QJsonArray frameArray = spriteDoc["frames"].toArray();
        int frameCounter = 0;

        // Deserialize each frame
        for(const QJsonValue &frameValue : frameArray)
        {
            QImage frame(width, height, QImage::Format_ARGB32);

            // Deserialize each row
            int y = 0;
            const QJsonArray rows = frameValue["frame" + QString::number(frameCounter)].toArray();
            for(const QJsonValue &row : rows)
            {
                // Deserialize each pixel
                int x = 0;
                const QJsonArray rowPixels = row.toArray();
                for(const QJsonValue &pixel : rowPixels)
                {
                    // Set the corresponding pixel's color values to the deserialized color values.
                    QJsonArray colArray = pixel.toArray();
                    frame.setPixelColor(x, y, QColor(colArray[0].toInt(), colArray[1].toInt(), colArray[2].toInt(), colArray[3].toInt()));
                    x++;
                }
                y++;
            }

            frameCounter++;
            loadedFrames.push_back(frame);
        }

        // Replace the frames with the new, deserialized frames
        frames = loadedFrames;

        // Set the current frame to be the first frame
        currFrame = 0;

        // Update the MainWindow
        emit updateFrameList(frames.size(), 0);
        displayCurrentFrame();
        updateSizeLabel();
    }

}

/**
 * @brief SpriteEditor::brushMode For setting the current tool to brush-mode.
 */
void SpriteEditor::brushMode()
{
    currTool = SpriteEditor::BRUSH;
}

/**
 * @brief SpriteEditor::eraserMode For setting the current tool to eraser-mode.
 */
void SpriteEditor::eraserMode()
{
    currTool = SpriteEditor::ERASER;
}

/**
 * @brief SpriteEditor::mirrorMode For setting the current tool to mirror pen mode.
 */
void SpriteEditor::mirrorMode()
{
    currTool = SpriteEditor::MIRROR;
}

/**
 * @brief SpriteEditor::frameChanged Signals that the frame selected has changed, and passes in the index of the new frame that's selected.
 * @param index
 */
void SpriteEditor::frameChanged(int index)
{
    currFrame = index;

    // The index will be -1 when opening a new file, so the load() method should handle displayCurrentFrame() instead
    if (index == -1)
    {
        return;
    }
    displayCurrentFrame();

    // If frame is 1 there is no previous frame to draw behind for the onion layer
    if (currFrame != 0)
    {
        QImage scaledFrame = frames[currFrame - 1].scaled(512, 512, Qt::KeepAspectRatio);

        // Opacity conversions for images found at https://stackoverflow.com/questions/43922099/modify-alpha-channel-transparency-of-a-windowless-qlabel
        QPixmap input = QPixmap::fromImage(scaledFrame);
        QPixmap output(input.size());
        output.fill(Qt::transparent);
        QPainter p(&output);
        p.setOpacity(0.2);
        p.drawPixmap(0, 0, input);
        p.end();

        emit updateOnion(&output);
    }
    else
    {
        QPixmap output = QPixmap::fromImage(QImage());
        emit updateOnion(&output);
    }
}

/**
 * @brief SpriteEditor::deleteFrame Removes the currently selected frame. If it's the first frame, then it just clears the image of it.
 */
void SpriteEditor::deleteFrame()
{
    //If it's the first frame, then just clear it.
    if ((int)frames.size() <= 1)
    {
        frames[currFrame].fill(QColor(0,0,0,0));
    }
    //Or else delete this frame
    else
    {
        frames.erase(frames.begin() + currFrame);
        if(currFrame != 0)
        {
            currFrame--;
        }

        emit removeFrameFromList(currFrame);
    }

    //Display on canvas
    displayCurrentFrame();
}

/**
 * @brief SpriteEditor::createNewFrame Creates a new frame after the currently selected frame.
 */
void SpriteEditor::createNewFrame()
{
    //If it's on the last frame, then just add another frame to the end.
    if (currFrame == (int) frames.size() - 1)
    {
        frames.push_back(QImage(width,height,QImage::Format_ARGB32));
        currFrame++;
        frames[currFrame].fill(QColor(0,0,0,0));
    }

    //Or else add a frame right after the current frame
    else
    {
        currFrame++;
        frames.insert(frames.begin() + currFrame, QImage(width,height,QImage::Format_ARGB32));
        frames[currFrame].fill(QColor(0,0,0,0));
    }

    //Update the frame dropdown and display
    emit addFrameToList(QString("Frame ") +  QString::number((int) frames.size()));
    displayCurrentFrame();
}

/**
 * @brief SpriteEditor::duplicateFrame Creates a new frame with the same image as the previously selected frame.
 */
void SpriteEditor::duplicateFrame()
{
    createNewFrame();

    //Set the image to the same as the previous image
    frames[currFrame] = frames[currFrame-1];

    displayCurrentFrame();
}

/**
 * @brief SpriteEditor::setColorOfPixel Set the color of a specified pixel to a specified color
 * @param mousePos The position of the mouse on the canvas
 */
void SpriteEditor::setColorOfPixel(QPointF mousePos)
{
    //If we're not in drawing mode, don't allow changing of pixels
    if(!allowDrawing)
    {
        return;
    }

    //Set boundaries for where inputs should be ignored
    if (!((mousePos.x() >= 0 && mousePos.x() < 512) && (mousePos.y() >= 0 && mousePos.y() < 512)))
    {
        return;
    }

    //Change pixels on canvas according to mouse position, current tool, and current color
    switch (currTool)
    {
    case BRUSH:
        frames[currFrame].setPixelColor(mousePos.x() * width/512, mousePos.y() * height/512, currColor);
        break;
    case ERASER:
        frames[currFrame].setPixelColor(mousePos.x() * width/512, mousePos.y() * height/512, QColor(0, 0, 0, 0)); // White, but transparent
        break;
    case MIRROR:
        frames[currFrame].setPixelColor(mousePos.x() * width/512, mousePos.y() * height/512, currColor);
        frames[currFrame].setPixelColor((512 - mousePos.x()) * width/512, mousePos.y() * height/512, currColor);
        break;
    default:
        break;
    }

    //Display the updated canvas
    displayCurrentFrame();
}

/**
 * @brief SpriteEditor::displayCurrentFrame Display the currently selected frame
 */
void SpriteEditor::displayCurrentFrame()
{
    QImage scaledFrame = frames[currFrame].scaled(512, 512, Qt::KeepAspectRatio);
    emit updateMainCanvas(&scaledFrame);
}

/**
 * @brief SpriteEditor::updateColor Update the currently selected color for drawing
 * @param newColor
 */
void SpriteEditor::updateColor(QColor newColor)
{
    currColor = newColor;
}

/**
 * @brief SpriteEditor::getCurrentColor Get the currently selected color for drawing
 * @return The current color
 */
QColor SpriteEditor::getCurrentColor()
{
    return currColor;
}

/**
 * @brief SpriteEditor::advancePreview Advances and displays the next frame of the preview animation
 */
void SpriteEditor::advancePreview()
{
    previewCurrFrame = (previewCurrFrame + 1) % frames.size();
    emit updatePreview(&frames[previewCurrFrame]);
    QTimer::singleShot(1000/fps, Qt::TimerType::PreciseTimer, this, &SpriteEditor::advancePreview);
}

/**
 * @brief SpriteEditor::updateFps Update the frames per second of the preview animation
 * @param newFps
 */
void SpriteEditor::updateFps(int newFps)
{
    fps = newFps;
}

/**
 * @brief SpriteEditor::newSprite Resets the SpriteEditor for creating a new sprite of a certain size
 * @param size The side length of the square Sprite dimensions
 */
void SpriteEditor::newSprite(int size)
{
    //Clear the frames, set the size, set the current frame to the first frame, put an empty iamge as the first frame, and update MainWindow.
    frames.clear();
    height = size;
    width = size;
    currFrame = 0;
    currTool = SpriteEditor::BRUSH;
    frames.push_back(QImage(size,size,QImage::Format_ARGB32));
    frames[currFrame].fill(QColor(0,0,0,0));
    displayCurrentFrame();
    updateSizeLabel();
    emit updateFrameList(1,0);
}

/**
 * @brief SpriteEditor::updateSizeLabel Updates the size label based on the current size
 */
void SpriteEditor::updateSizeLabel()
{
    switch(height)
    {
    case 64:
        emit newSizeLabel("64x64");
        break;
    case 32:
        emit newSizeLabel("32x32");
        break;
    case 16:
        emit newSizeLabel("16x16");
        break;
    case 8:
        emit newSizeLabel("8x8");
        break;
    default:
        emit newSizeLabel("");
    }
}

/**
 * @brief SpriteEditor::setDrawingMode Controls whether drawing mode is on or off
 * @param mode Whether drawing should be allowed
 */
void SpriteEditor::setDrawingMode(bool mode)
{
    allowDrawing = mode;
    if(mode)
    {
        displayCurrentFrame();
    }
}
