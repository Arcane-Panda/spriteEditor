/* Alex Tokita, Andrew Hokanson, Austin Li, Jonah Thomas, and Lucas Zagal
 * CS3505 - A7 Sprite Editor Implementation
 * 5 April 2023
 */

#include "canvas.h"

Canvas::Canvas(QWidget* parent) : QLabel(parent)
{
}

void Canvas::mousePressEvent(QMouseEvent* event)
{
    emit canvasClicked(event->position());
}

void Canvas::mouseMoveEvent(QMouseEvent* event)
{
    emit canvasClicked(event->position());
}
