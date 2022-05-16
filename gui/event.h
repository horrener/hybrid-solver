//
// Created by Artour on 15.05.2022.
//

#ifndef HYBRID_SOLVER_GUI_EVENT_H
#define HYBRID_SOLVER_GUI_EVENT_H

#include "../core/event.h"

#include <QGraphicsItem>

namespace gui {

class Gate : public QGraphicsItem {
public:
    explicit Gate(QObject *parent = nullptr);

private:
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    [[nodiscard]] QRectF boundingRect() const override;
};

} // gui

#endif//HYBRID_SOLVER_GUI_EVENT_H
