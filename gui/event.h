//
// Created by Artour on 15.05.2022.
//

#ifndef HYBRID_SOLVER_GUI_EVENT_H
#define HYBRID_SOLVER_GUI_EVENT_H

#include <QGraphicsItem>

namespace core {
class Gate;
class BasicEvent;
class Node;
}

namespace gui {

class Gate : public QGraphicsItem {
public:
    explicit Gate(core::Gate* gate, QObject *parent = nullptr);
    [[nodiscard]] core::Gate* gate() const { return _gate; }
    [[nodiscard]] std::vector<QGraphicsItem*> children() const { return _children; }

    void addChild(QGraphicsItem* child) { _children.push_back(child); }

private:
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    [[nodiscard]] QRectF boundingRect() const override;

    core::Gate* _gate;
    double _width = 100, _height = 100;
    std::vector<QGraphicsItem*> _children;
};

class BasicEvent : public QGraphicsItem {
public:
    explicit BasicEvent(core::BasicEvent* basic_event);
    [[nodiscard]] core::BasicEvent* basicEvent() const { return _basic_event; }

private:
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;
    [[nodiscard]] QRectF boundingRect() const override;

    core::BasicEvent* _basic_event;
    double _width = 100, _height = 100;
};

} // gui

#endif//HYBRID_SOLVER_GUI_EVENT_H
