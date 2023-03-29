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
