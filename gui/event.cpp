//
// Created by Artour on 15.05.2022.
//

#include "event.h"

#include <QPainter>
#include <QPainterPath>

namespace gui {

Gate::Gate(QObject *parent) : QGraphicsItem() {

}

void Gate::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    QPainterPath path;
    /*
    path.moveTo(0, 100);
    path.arcTo(-50 / 2, 0, 100, 100 * 2, 0, 180);
    path.closeSubpath();
     */

    QRectF rectangle(-50, 0, 50 * 2, 100 * 2);
    path.arcMoveTo(rectangle, 0);
    path.arcTo(rectangle, 0, 180);
    double lowerArc = 0.25;
    rectangle.setHeight(rectangle.height() * lowerArc);
    rectangle.moveTop(100 * (1 - lowerArc));
    path.arcMoveTo(rectangle, 0);
    path.arcTo(rectangle, 0, 180);
    path.arcMoveTo(rectangle, 90);
    // path.lineTo(0, 100);

    painter->setPen(Qt::black);

    painter->drawPath(path);
}

QRectF Gate::boundingRect() const {
    return {};
}

} // gui
