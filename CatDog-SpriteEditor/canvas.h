/* Alex Tokita, Andrew Hokanson, Austin Li, Jonah Thomas, and Lucas Zagal
 * CS3505 - A7 Sprite Editor Implementation
 * 5 April 2023
 *
 * Code Style Review by: Lucas
 */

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
