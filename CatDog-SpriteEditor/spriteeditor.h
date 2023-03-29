#ifndef SPRITEEDITOR_H
#define SPRITEEDITOR_H

#include <vector>
#include <QImage>
#include <QColor>
#include <QTimer>
#include <string>
using std::vector;
using std::string;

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
    int width;
    int height;
    int fps;

public slots:
    void save(std::string filename);
    void load(std::string filename);
    void setColorOfPixel(QPointF);
    void brushMode();
    void eraserMode();

signals:
    void updatePreview(QImage* img);
    void updateMainCanvas(QImage* img);
};

#endif // SPRITEEDITOR_H
