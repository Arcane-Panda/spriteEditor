#ifndef SPRITEEDITOR_H
#define SPRITEEDITOR_H

#include <vector>
#include <QImage>
#include <QColor>
#include <QTimer>
#include <string>
#include <iostream>
using std::vector;
using std::string;
using std::cout;
using std::endl;
//TODO Remove debug includes


class SpriteEditor : public QObject
{
    Q_OBJECT
public:
    SpriteEditor();

private:
    enum TOOL_TYPES
    {
        BRUSH,
        ERASER,
        MIRROR,
    };
    vector<QImage> frames;
    QColor currColor;
    enum TOOL_TYPES currTool;
    int currFrame;
    int previewCurrFrame;
    int width;
    int height;
    int fps;

    void advancePreview();

public:
    QColor getCurrentColor();

public slots:
    void save(std::string filename);
    void load(std::string filename);
    void setColorOfPixel(QPointF);
    void brushMode();
    void eraserMode();
    void mirrorMode();
    void createNewFrame();
    void deleteFrame();
    void duplicateFrame();
    void frameChanged(int index);
    void updateColor(QColor);
    void updateFps(int);

signals:
    void updatePreview(QImage* img);
    void updateMainCanvas(QImage* img);
    void addFrameToList(QString frameName);
    void removeFrameFromList();

private:
    void displayCurrentFrame();
};

#endif // SPRITEEDITOR_H
