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

void SpriteEditor::createNewFrame()
{

    if (currFrame == (int) frames.size() - 1)
    {
        cout << "Last frame in list" << endl;
        frames.push_back(QImage(32,32,QImage::Format_ARGB32));
        currFrame++;
        frames[currFrame].fill(QColor(0,0,0,0));
    }
    else
    {
        cout << "Added frame after current" << endl;
        currFrame++;
        frames.insert(frames.begin() + currFrame, QImage(32,32,QImage::Format_ARGB32));
        frames[currFrame].fill(QColor(0,0,0,0));
    }

    QImage scaledFrame = frames[currFrame].scaled(500, 500, Qt::KeepAspectRatio);
    emit updateMainCanvas(&scaledFrame);
    cout << ((int) frames.size()) << endl;
    emit addFrameToList(QString("Frame ") +  QString::number((int) frames.size() + 1));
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
    default:
        break;
    }

    QImage scaledFrame = frames[currFrame].scaled(500, 500, Qt::KeepAspectRatio);
    emit updateMainCanvas(&scaledFrame);
}
