//
// Created by Artour on 15.05.2022.
//

#ifndef HYBRID_SOLVER_GUI_EVENT_H
#define HYBRID_SOLVER_GUI_EVENT_H

#include <QGraphicsItem>
#include <QFont>
#include <QLabel>
#include <QGraphicsProxyWidget>

#include <iostream>
#include <vector>
#include <algorithm>

namespace core {
class Gate;
class BasicEvent;
class Node;
}

namespace gui {

class Gate;

class Node : public QGraphicsItem {
public:
    explicit Node(core::Node* node, Gate* parent);

    void select() { _selected = true; }
    void unselect() { _selected = false; }

    [[nodiscard]] bool selected() const { return _selected; }
    [[nodiscard]] core::Node* node() const { return _node; }
    [[nodiscard]] Gate* parent() const { return _parent; }
    virtual std::string type_() = 0;

    void setName(const std::string& name);

protected:
    int _box_width = 200, _box_height = 100;

    QFont _name_font{"Times New Roman", 22};
    QLabel* _name_label;
    QGraphicsProxyWidget _name_proxy{this};

private:
    void setNameLabel(QString text);

    bool _selected;
    core::Node* _node;
    Gate* _parent;
};

class Gate : public Node {
public:
    explicit Gate(core::Gate* gate, Gate* parent_, QObject *parent = nullptr);
    [[nodiscard]] core::Gate* gate() const { return _gate; }
    [[nodiscard]] std::vector<Node*> children() const { return _children; }

    [[nodiscard]] QPoint topConnectPoint() const { return {_box_width / 2, 0}; }
    [[nodiscard]] QPoint bottomConnectPoint() const { return { _box_width / 2, _box_height + _gate_height / 2 }; }

    [[nodiscard]] std::string type_() override { return "Gate"; }

    void setOperator(unsigned short operator_);

    void addChild(Node* child) { _children.push_back(child); }
    void removeChild(Node* child) {
        auto iter = std::find(_children.begin(), _children.end(), child);
        _children.erase(iter);
    }

private:
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    [[nodiscard]] QRectF boundingRect() const override;
    void setOperatorText(const QString& text);

    static std::string operatorStr(core::Gate*);

    core::Gate* _gate;
    std::vector<Node*> _children;

    int _gate_width = 100, _gate_height = 200;

    QFont _operator_font{"Times New Roman", 25, /*QFont::Bold*/};
    QLabel* _operator_label;
    QGraphicsProxyWidget _operator_proxy{this};
};

class BasicEvent : public Node {
public:
    explicit BasicEvent(core::BasicEvent* basic_event, Gate* parent_);
    [[nodiscard]] core::BasicEvent* basicEvent() const { return _basic_event; }
    [[nodiscard]] QPoint topConnectPoint() const { return {_box_width / 2, 0}; }
    [[nodiscard]] std::string type_() override { return "Basic Event"; }

    void setProb(double prob);

private:
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;
    [[nodiscard]] QRectF boundingRect() const override;
    void setProbText(const QString& text);

    core::BasicEvent* _basic_event;

    int _event_width = 100, _event_height = 100;
};

} // gui

#endif //HYBRID_SOLVER_GUI_EVENT_H
