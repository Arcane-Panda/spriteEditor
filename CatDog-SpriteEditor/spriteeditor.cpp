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
}

void SpriteEditor::save(string filename)
{

}

void SpriteEditor::load(string filename)
{

}

void SpriteEditor::setColorOfPixel(QColor color, int x, int y)
{
    frames[currFrame].setPixelColor(10, 10, currColor);
    frames[currFrame].fill(currColor);

    QImage scaledFrame = frames[currFrame].scaled(500, 500, Qt::KeepAspectRatio);
    emit updateMainCanvas(&scaledFrame);
}
