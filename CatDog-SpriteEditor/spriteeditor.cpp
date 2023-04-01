#include "spriteeditor.h"

SpriteEditor::SpriteEditor()
{
    width = 32;
    height = 32;
    fps = 1;
    currFrame = 0;
    currColor= QColor(0, 0, 0, 255);
    currTool = SpriteEditor::BRUSH;
    frames = vector<QImage>();
    frames.push_back(QImage(32,32,QImage::Format_ARGB32));
    frames[currFrame].fill(QColor(0,0,0,0));

    QTimer::singleShot(1000/fps, Qt::TimerType::PreciseTimer, this, &SpriteEditor::advancePreview);
}

void SpriteEditor::save(QString filename)
{
    QJsonObject spriteObject;

    QJsonArray serializedFrames;
    for(const QImage &frame : frames)
    {
        QByteArray frameDataArray;
        QBuffer buffer(&frameDataArray);
        buffer.open(QIODevice::WriteOnly);
        frame.save(&buffer, "PNG");
        QString frameData = QString(frameDataArray.toBase64());
        serializedFrames.append(frameData);;
    }

    spriteObject["width"] = width;
    spriteObject["height"] = height;
    spriteObject["frameCount"] = (int) frames.size();
    spriteObject["frames"] = serializedFrames;

    QJsonDocument spriteDoc(spriteObject);

    QFile spriteFile(filename);
    if (spriteFile.open(QIODevice::WriteOnly))
    {
       spriteFile.write(spriteDoc.toJson());
       spriteFile.close();
    }

    cout << spriteDoc.toJson(QJsonDocument::Indented).toStdString() << endl;
}

void SpriteEditor::load(QString filename)
{
    vector<QImage> loadedFrames;

    QFile file(filename);
    if(file.open(QIODevice::ReadOnly))
    {
        QByteArray spriteData = file.readAll();
        QJsonDocument spriteDoc = QJsonDocument::fromJson(spriteData);
        QJsonArray frameArray = spriteDoc["frames"].toArray();
        for(const auto &frameValue : frameArray)
        {
            QImage frame;
            QString frameString = frameValue.toString();
            QByteArray data = QByteArray::fromBase64(frameString.toUtf8());
            frame.loadFromData(data, "PNG");
            loadedFrames.push_back(frame);
        }

        frames = loadedFrames;
        width = spriteDoc["width"].toInt();
        height = spriteDoc["height"].toInt();

        currFrame = 0;
        emit updateFrameList(frames.size(), 0);
        displayCurrentFrame();
    }

}

void SpriteEditor::brushMode()
{
    currTool = SpriteEditor::BRUSH;
}

void SpriteEditor::eraserMode()
{
    currTool = SpriteEditor::ERASER;
}

void SpriteEditor::mirrorMode()
{
    currTool = SpriteEditor::MIRROR;
}

void SpriteEditor::frameChanged(int index)
{
    cout << "frame changed index: " << index << endl;
    currFrame = index;
    // The index will be -1 when opening a new file, so the load() method should handle displayCurrentFrame() instead
    if(index != -1)
        displayCurrentFrame();
}

void SpriteEditor::deleteFrame()
{
    cout << "Deleting Frame of Index " << currFrame << endl;
    if ((int)frames.size() <= 1)
    {
        cout<<"tried to remove final frame" << endl;
        frames[currFrame].fill(QColor(0,0,0,0));
    } else
    {
        frames.erase(frames.begin() + currFrame);
        if(currFrame != 0)
        {
            currFrame--;
        }

        emit removeFrameFromList();
    }


    displayCurrentFrame();

    cout << "frames size: " << (int) frames.size() << endl;
}

void SpriteEditor::createNewFrame()
{
    cout << "Adding Frame of Index " << currFrame + 1 << endl;
    if (currFrame == (int) frames.size() - 1)
    {
        frames.push_back(QImage(32,32,QImage::Format_ARGB32));
        currFrame++;
        frames[currFrame].fill(QColor(0,0,0,0));
    }
    else
    {
        currFrame++;
        frames.insert(frames.begin() + currFrame, QImage(32,32,QImage::Format_ARGB32));
        frames[currFrame].fill(QColor(0,0,0,0));
    }

    emit addFrameToList(QString("Frame ") +  QString::number((int) frames.size()));
    displayCurrentFrame();

    cout << "frames size: " << (int) frames.size() << endl;
}


void SpriteEditor::duplicateFrame()
{
    cout << "Adding Frame of Index " << currFrame + 1 << endl;
    createNewFrame();
    frames[currFrame] = frames[currFrame-1];
    displayCurrentFrame();
}

void SpriteEditor::setColorOfPixel(QPointF mousePos)
{
    if (!((mousePos.x() >= 0 && mousePos.x() < 500) && (mousePos.y() >= height && mousePos.y() < 500 + height)))
    {
        return;
    }
    switch (currTool)
    {
    case BRUSH:
        frames[currFrame].setPixelColor(mousePos.x() * width/500, mousePos.y() * height/500 - 2, currColor);
        break;
    case ERASER:
        frames[currFrame].setPixelColor(mousePos.x() * width/500, mousePos.y() * height/500 - 2, QColor(0, 0, 0, 0)); // White, but transparent
        break;
    case MIRROR:
        frames[currFrame].setPixelColor(mousePos.x() * width/500, mousePos.y() * height/500 - 2, currColor);
        frames[currFrame].setPixelColor((500 - mousePos.x()) * width/500, mousePos.y() * height/500 - 2, currColor);
        break;
    default:
        break;
    }

    displayCurrentFrame();
}

void SpriteEditor::displayCurrentFrame()
{
    QImage scaledFrame = frames[currFrame].scaled(500, 500, Qt::KeepAspectRatio);
    emit updateMainCanvas(&scaledFrame);
}

void SpriteEditor::updateColor(QColor newColor)
{
    currColor = newColor;
}

QColor SpriteEditor::getCurrentColor()
{
    return currColor;
}

void SpriteEditor::advancePreview()
{
    previewCurrFrame = (previewCurrFrame + 1) % frames.size();
    emit updatePreview(&frames[previewCurrFrame]);
    QTimer::singleShot(1000/fps, Qt::TimerType::PreciseTimer, this, &SpriteEditor::advancePreview);
}

void SpriteEditor::updateFps(int newFps)
{
    fps = newFps;
}


