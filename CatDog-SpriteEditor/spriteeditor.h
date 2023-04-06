/* Alex Tokita, Andrew Hokanson, Austin Li, Jonah Thomas, and Lucas Zagal
 * CS3505 - A7 Sprite Editor Implementation
 * 5 April 2023
 *
 * Code Style Review by: Andrew
 */

#ifndef SPRITEEDITOR_H
#define SPRITEEDITOR_H

#include <vector>
#include <QImage>
#include <QColor>
#include <QTimer>
#include <string>
#include <iostream>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include <QByteArray>
#include <QBuffer>
#include <QFile>
#include <QPainter>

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
    int previewCurrFrame;
    int width;
    int height;
    int fps;
    bool allowDrawing;

    void advancePreview();

public:
    QColor getCurrentColor();

public slots:
    void save(QString filename);
    void load(QString filename);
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
    void newSprite(int);
    void setDrawingMode(bool);

signals:
    void updateOnion(QPixmap* imgMap);
    void updatePreview(QImage* img);
    void updateMainCanvas(QImage* img);
    void updateFrameList(int numFrames, int index);
    void addFrameToList(QString);
    void removeFrameFromList(int newIndex);
    void newSizeLabel(QString);

private:
    void displayCurrentFrame();
    QJsonObject to_json_object() const;
    static SpriteEditor from_json_object(const QJsonObject &obj);
    void updateSizeLabel();
};

#endif // SPRITEEDITOR_H
