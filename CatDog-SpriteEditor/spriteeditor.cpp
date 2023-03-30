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

void SpriteEditor::save(string filename)
{

}

void SpriteEditor::load(string filename)
{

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
    displayCurrentFrame();
}

void SpriteEditor::deleteFrame()
{
    cout << "deleting" << endl;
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

    displayCurrentFrame();
    emit addFrameToList(QString("Frame ") +  QString::number((int) frames.size()));

    cout << "frames size: " << (int) frames.size() << endl;
}

void SpriteEditor::duplicateFrame()
{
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
