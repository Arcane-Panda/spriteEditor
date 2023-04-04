#include "spriteeditor.h"

/**
 * @brief SpriteEditor::SpriteEditor Constructor for a SpriteEditor object
 */
SpriteEditor::SpriteEditor()
{
    //set up initial values
    fps = 1;
    currColor= QColor(0, 0, 0, 255);
    currTool = SpriteEditor::BRUSH;
    frames = vector<QImage>();
    newSprite(32);

    QTimer::singleShot(1000/fps, Qt::TimerType::PreciseTimer, this, &SpriteEditor::advancePreview);
}

/**
 * @brief SpriteEditor::save Saves the data of the SpriteEditor object using Json-encoded PNGs
 * @param filename The filename to save to
 */
void SpriteEditor::save(QString filename)
{
    QJsonObject spriteObject;     //to store the entire object


    QJsonArray serializedFrames;
    //serialize the frames
    for(int i = 0; i < (int) frames.size(); i++)
    {
        QJsonObject serializedFrame;

        QJsonArray rows;
        for(int row = 0; row < height; row ++)
        {
            QJsonArray colors;
            for(int col = 0; col < width; col++)
            {
                QColor color(frames[i].pixelColor(col, row));
                colors.append(QJsonArray{color.red(), color.green(), color.blue(), color.alpha()});
            }
             rows.append(colors);
        }
        serializedFrame = {{"frame" + QString::number(i), rows}};
        serializedFrames.append(serializedFrame);
    }

    //serialize the fields
    spriteObject["width"] = width;
    spriteObject["height"] = height;
    spriteObject["frameCount"] = (int) frames.size();
    spriteObject["frames"] = serializedFrames;

    //make and write to the file
    QJsonDocument spriteDoc(spriteObject);
    QFile spriteFile(filename);
    if (spriteFile.open(QIODevice::WriteOnly))
    {
       spriteFile.write(spriteDoc.toJson());
       spriteFile.close();
    }

    cout << spriteDoc.toJson(QJsonDocument::Indented).toStdString() << endl;
}

/**
 * @brief SpriteEditor::load Loads an instance of a SpriteEditor object using JSON deserialization.
 * @param filename The filename to save to
 */
void SpriteEditor::load(QString filename)
{
    vector<QImage> loadedFrames;

    QFile file(filename);
    if(file.open(QIODevice::ReadOnly))
    {

        QByteArray spriteData = file.readAll();
        QJsonDocument spriteDoc = QJsonDocument::fromJson(spriteData);
        width = spriteDoc["width"].toInt();
        height = spriteDoc["height"].toInt();

        QJsonArray frameArray = spriteDoc["frames"].toArray();
        int frameCounter = 0;
        for(const QJsonValue &frameValue : frameArray)
        {
            int y = 0;
            QImage frame(width, height, QImage::Format_ARGB32);
            for(const QJsonValue &row : frameValue["frame" + QString::number(frameCounter)].toArray())
            {
                int x = 0;
                for(const QJsonValue col : row.toArray())
                {
                    QJsonArray colArray = col.toArray();
                    cout << x << ", " << y << endl;
                    frame.setPixelColor(x, y, QColor(colArray[0].toInt(), colArray[1].toInt(), colArray[2].toInt(), colArray[3].toInt()));
                    x++;
                }
                y++;
            }

            frameCounter++;
            loadedFrames.push_back(frame);
        }

        frames = loadedFrames;


        emit updateFrameList(frames.size(), 0);
        currFrame = 0;
        displayCurrentFrame();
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
    cout << "frame changed index: " << index << endl;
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
        QImage scaledFrame = frames[currFrame - 1].scaled(500, 500, Qt::KeepAspectRatio);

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
    cout << "Deleting Frame of Index " << currFrame << endl;

    //If it's the first frame, then just clear it.
    if ((int)frames.size() <= 1)
    {
        cout<<"tried to remove final frame" << endl;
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

    cout << "frames size: " << (int) frames.size() << endl;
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
    if (!((mousePos.x() >= 0 && mousePos.x() < 500) && ((mousePos.y() - 40) >= 0 && (mousePos.y() - 40) < 500)))
    {
        return;
    }
    switch (currTool)
    {
    case BRUSH:
        frames[currFrame].setPixelColor(mousePos.x() * width/500, (mousePos.y() - 40) * height/500, currColor);
        break;
    case ERASER:
        frames[currFrame].setPixelColor(mousePos.x() * width/500, (mousePos.y() - 40) * height/500, QColor(0, 0, 0, 0)); // White, but transparent
        break;
    case MIRROR:
        frames[currFrame].setPixelColor(mousePos.x() * width/500, (mousePos.y() - 40) * height/500, currColor);
        frames[currFrame].setPixelColor((500 - mousePos.x()) * width/500, (mousePos.y() - 40) * height/500, currColor);
        break;
    default:
        break;
    }

    displayCurrentFrame();
}

/**
 * @brief SpriteEditor::displayCurrentFrame Display the currently selected frame
 */
void SpriteEditor::displayCurrentFrame()
{
    QImage scaledFrame = frames[currFrame].scaled(500, 500, Qt::KeepAspectRatio);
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

void SpriteEditor::newSprite(int size)
{
    frames.clear();
    height = size;
    width = size;
    currFrame = 0;
    frames.push_back(QImage(size,size,QImage::Format_ARGB32));
    frames[currFrame].fill(QColor(0,0,0,0));
    displayCurrentFrame();
    emit updateFrameList(1,0);
}
