//
// Created by Artour on 15.05.2022.
//

#include "graphics_view.h"

#include <QWheelEvent>

namespace gui {

void GraphicsView::wheelEvent(QWheelEvent *event) {
    if (event->modifiers() & Qt::ControlModifier) {
        if (event->angleDelta().y() > 0)
            zoomIn(5);
        else
            zoomOut(5);
        event->accept();
    } else {
        QGraphicsView::wheelEvent(event);
    }
}

void GraphicsView::setZoom(int level) {
    if (level == _zoom)
        return;
    if (level < _minZoomLevel)
        level = _minZoomLevel;

    double scaleValue = 0.005 * level;
    QTransform matrix;
    matrix.scale(scaleValue, scaleValue);
    this->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    this->setTransform(matrix);
    this->setTransformationAnchor(QGraphicsView::NoAnchor);
    _zoom = level;

    emit zoomChanged(level);
}

void GraphicsView::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        // Store original position.
        _originX = event->position().x();
        _originY = event->position().y();
    }
    QGraphicsView::mousePressEvent(event);
}

void GraphicsView::mouseMoveEvent(QMouseEvent *event) {
    if (event->buttons() & Qt::LeftButton) {
        QPointF oldp = mapToScene(_originX, _originY);
        QPointF newP = mapToScene(event->pos());
        QPointF translation = newP - oldp;

        translate(translation.x(), translation.y());

        _originX = event->position().x();
        _originY = event->position().y();
    }
    QGraphicsView::mouseMoveEvent(event);
}

} // gui