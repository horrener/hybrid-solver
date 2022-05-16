//
// Created by Artour on 15.05.2022.
//

#include "event.h"

#include "../core/event.h"

#include <QPainter>
#include <QPainterPath>

namespace gui {

Gate::Gate(core::Gate* gate, QObject *parent) : QGraphicsItem(), _gate(gate) {

}

void Gate::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    QPainterPath path;

    switch (_gate->operator_()) {
        case core::Gate::AND:
            path.moveTo(0, 100);
            path.arcTo(-50 / 2, 0, 100, 100 * 2, 0, 180);
            path.closeSubpath();
            break;
        case core::Gate::OR:
            QRectF rectangle(-50, 0, 50 * 2, 100 * 2);
            path.arcMoveTo(rectangle, 0);
            path.arcTo(rectangle, 0, 180);
            double lowerArc = 0.25;
            rectangle.setHeight(rectangle.height() * lowerArc);
            rectangle.moveTop(100 * (1 - lowerArc));
            path.arcMoveTo(rectangle, 0);
            path.arcTo(rectangle, 0, 180);
            path.arcMoveTo(rectangle, 90);
            break;
    }

    painter->setPen(Qt::black);

    painter->drawPath(path);
}

QRectF Gate::boundingRect() const {
    return {0, 0, _width, _height};
}

BasicEvent::BasicEvent(core::BasicEvent* basic_event) : _basic_event(basic_event) {

}

void BasicEvent::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    painter->setPen(Qt::black);
    painter->drawEllipse(boundingRect());
}

QRectF BasicEvent::boundingRect() const {
    return {0, 0, _width, _height};
}

} // gui
