//
// Created by Artour on 15.05.2022.
//

#ifndef HYBRID_SOLVER_GUI_EVENT_H
#define HYBRID_SOLVER_GUI_EVENT_H

#include <QGraphicsItem>
#include <QFont>
#include <QLabel>
#include <QGraphicsProxyWidget>

namespace core {
class Gate;
class BasicEvent;
class Node;
}

namespace gui {

class Node : public QGraphicsItem {
public:
    explicit Node(core::Node* node);
    void select() { _selected = true; }
    void unselect() { _selected = false; }
    [[nodiscard]] bool selected() const { return _selected; }
    [[nodiscard]] core::Node* node() const { return _node; }
    virtual std::string type_() = 0;

protected:
    int _box_width = 200, _box_height = 100;

    QFont _name_font{"Times New Roman", 22};
    QLabel* _name_label;
    QGraphicsProxyWidget _name_proxy{this};

private:
    bool _selected;
    core::Node* _node;
};

class Gate : public Node {
public:
    explicit Gate(core::Gate* gate, QObject *parent = nullptr);
    [[nodiscard]] core::Gate* gate() const { return _gate; }
    [[nodiscard]] std::vector<QGraphicsItem*> children() const { return _children; }
    [[nodiscard]] QPoint topConnectPoint() const { return {_box_width / 2, 0}; }
    [[nodiscard]] QPoint bottomConnectPoint() const { return { _box_width / 2, _box_height + _gate_height / 2 }; }
    [[nodiscard]] std::string type_() override { return "Gate"; }

    void addChild(QGraphicsItem* child) { _children.push_back(child); }

private:
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    [[nodiscard]] QRectF boundingRect() const override;

    static std::string operatorStr(core::Gate*);

    core::Gate* _gate;
    std::vector<QGraphicsItem*> _children;

    int _gate_width = 100, _gate_height = 200;

    QFont _operator_font{"Times New Roman", 25, /*QFont::Bold*/};
    QLabel* _operator_label;
    QGraphicsProxyWidget _operator_proxy{this};
};

class BasicEvent : public Node {
public:
    explicit BasicEvent(core::BasicEvent* basic_event);
    [[nodiscard]] core::BasicEvent* basicEvent() const { return _basic_event; }
    [[nodiscard]] QPoint topConnectPoint() const { return {_box_width / 2, 0}; }
    [[nodiscard]] std::string type_() override { return "Basic Event"; }

private:
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;
    [[nodiscard]] QRectF boundingRect() const override;

    core::BasicEvent* _basic_event;

    int _event_width = 100, _event_height = 100;
};

} // gui

#endif //HYBRID_SOLVER_GUI_EVENT_H
