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

void SpriteEditor::setColorOfPixel(QPointF mousePos)
{
    switch (currTool)
    {
    case BRUSH:
        // TODO Check if inside of canvas coordinates before setPixelColor
        if ((mousePos.x() >= 0 && mousePos.x() <= 500) && (mousePos.y() >= 0 && mousePos.y() <= 500))
        {
            frames[currFrame].setPixelColor(mousePos.x() * width/500, mousePos.y() * height/500 - 2, currColor);
        }
        break;
    case ERASER:
        // TODO Check if inside of canvas coordinates before setPixelColor
        if ((mousePos.x() >= 0 && mousePos.x() <= 500) && (mousePos.y() >= 0 && mousePos.y() <= 500))
        {
            frames[currFrame].setPixelColor(mousePos.x() * width/500, mousePos.y() * height/500 - 2, QColor(0, 0, 0, 0)); // White, but transparent
        }
        break;
    default:
        break;
    }

    //frames[currFrame].fill(currColor);

    QImage scaledFrame = frames[currFrame].scaled(500, 500, Qt::KeepAspectRatio);
    emit updateMainCanvas(&scaledFrame);
}
