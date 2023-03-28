#ifndef SPRITEEDITOR_H
#define SPRITEEDITOR_H

#include <vector>
#include <QImage>
#include <QColor>
#include <QTimer>
#include <string>
using std::vector;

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
    save(string filename);
    load(string filename);
    setColorOfPixel(QColor color, int x, int y);

signals:
    updatePreview(QImage* img);
};

#endif // SPRITEEDITOR_H
