/* Alex Tokita, Andrew Hokanson, Austin Li, Jonah Thomas, and Lucas Zagal
 * CS3505 - A7 Sprite Editor Implementation
 * 5 April 2023
 *
 * This class is a subclass of QLabel, allowing us to capture mouse events for the purpose of drawing
 *
 * Code Style Review by: Andrew
 */

#include "canvas.h"

/**
 * @brief Canvas Creates a new blank canvas
 */
Canvas::Canvas(QWidget* parent) : QLabel(parent)
{
}

/**
 * @brief mousePressEvent signals that a mouse press has occurred on the Canvas
 */
void Canvas::mousePressEvent(QMouseEvent* event)
{
    emit canvasClicked(event->position());
}

/**
 * @brief mouseMoveEvent signals that a mouse movement has occurred on the Canvas
 */
void Canvas::mouseMoveEvent(QMouseEvent* event)
{
    emit canvasClicked(event->position());
}
