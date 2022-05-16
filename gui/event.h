//
// Created by Artour on 15.05.2022.
//

#ifndef HYBRID_SOLVER_GUI_EVENT_H
#define HYBRID_SOLVER_GUI_EVENT_H

#include "../core/event.h"

#include <QGraphicsItem>

namespace core {
class Gate;
class BasicEvent;
}

namespace gui {

class Gate : public QGraphicsItem {
public:
    explicit Gate(core::Gate* gate, QObject *parent = nullptr);

private:
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    [[nodiscard]] QRectF boundingRect() const override;

    core::Gate* _gate;
    double _width = 100, _height = 100;
};

class BasicEvent : public QGraphicsItem {
public:
    explicit BasicEvent(core::BasicEvent* basic_event);

private:
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;
    [[nodiscard]] QRectF boundingRect() const override;

    core::BasicEvent* _basic_event;
    double _width = 100, _height = 100;
};

} // gui

#endif//HYBRID_SOLVER_GUI_EVENT_H
