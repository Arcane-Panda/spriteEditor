#include "spriteeditor.h"

SpriteEditor::SpriteEditor()
{
    width = 32;
    height = 32;
    fps = 1;
    currFrame = 0;
    currColor = QColor::black();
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

}
