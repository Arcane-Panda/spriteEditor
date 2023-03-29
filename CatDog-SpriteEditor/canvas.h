#ifndef CANVAS_H
#define CANVAS_H

#include <QLabel>
#include <QMouseEvent>

class Canvas : public QLabel
{
    Q_OBJECT
public:
    Canvas(QWidget* parent);

    void mousePressEvent(QMouseEvent* event);
    void mouseMoveEvent(QMouseEvent* event);

signals:
    void canvasClicked(QPointF);
};

#endif // CANVAS_H
