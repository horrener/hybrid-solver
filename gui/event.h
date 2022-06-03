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
#include <utility>
#include <vector>
#include <algorithm>

namespace core {
class FaultTree;

class Gate;
class BasicEvent;
class Node;

class Event;
class InitEvent;
class FuncEvent;
class Sequence;
class Path;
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

    QFont _name_font{"Lato Light", 18};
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

    void addChild(Node* child, bool newly = false);
    void removeChild(Node* child);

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

    QFont _prob_font{"Lato Light", 18};
    QLabel* _prob_label;
    QGraphicsProxyWidget _prob_proxy{this};
};

class Event : public QGraphicsItem {
public:
    void select() { _selected = true; }
    void unselect() { _selected = false; }

    [[nodiscard]] bool selected() const { return _selected; }

private:
    bool _selected = false;
};

class NamedEvent : public Event {
public:
    explicit NamedEvent(core::Event* event);

    [[nodiscard]] QString name() const;
    void setName(const QString& name);

protected:
    void setNameText(QString text);
    virtual void updateLabelPos() = 0;

    QFont _name_font{"Lato Light", 18};
    QLabel* _name_label;
    QGraphicsProxyWidget _name_proxy{this};

    core::Event* _event;
};

class RectEvent : public NamedEvent {
public:
    explicit RectEvent(core::Event* event);

    [[nodiscard]] QPoint leftConnectingPoint() const { return {0, _rect_height / 2}; }
    [[nodiscard]] QPoint rightConnectingPoint() const { return {_rect_width, _rect_height / 2}; }

protected:
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;
    [[nodiscard]] QRectF boundingRect() const override;

    void updateLabelPos() override;

    int _rect_width = 200, _rect_height = 100;
};

class Path;

class FuncEvent : public NamedEvent {
public:
    explicit FuncEvent(core::FuncEvent* funcEvent, Path* parent);

    [[nodiscard]] core::FuncEvent* fork() const { return _funcEvent; }

    void addPath(Path* path, bool newly = false);
    void removePath(Path* path);
    [[nodiscard]] std::vector<Path*> paths() const { return _paths; }
    [[nodiscard]] Path* successPath() const;
    [[nodiscard]] Path* failurePath() const;
    [[nodiscard]] Path* parentPath() const { return _parentPath; }

    [[nodiscard]] QPoint leftConnectingPoint() const { return {0, _rect_height / 2}; }
    [[nodiscard]] QPoint rightConnectingPoint() const { return {_rect_width + _triangle_width, _rect_height / 2}; }

protected:
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;
    [[nodiscard]] QRectF boundingRect() const override;

    void updateLabelPos() override;

    int _rect_width = 180, _rect_height = 100, _triangle_width = 40;

private:
    core::FuncEvent* _funcEvent;
    std::vector<Path*> _paths;

    Path* _parentPath;
};

class InitEvent : public RectEvent {
public:
    explicit InitEvent(core::InitEvent* initEvent);

    void setFork(FuncEvent* fork);
    [[nodiscard]] FuncEvent* fork() const { return _fork; }

private:
    core::InitEvent* _initEvent;
    FuncEvent* _fork = nullptr;
};

class Sequence : public RectEvent {
public:
    explicit Sequence(core::Sequence* sequence, Path* parent);

    [[nodiscard]] core::Sequence* sequence() const { return _sequence; }
    [[nodiscard]] Path* parentPath() const { return _parentPath; }

private:
    core::Sequence* _sequence;

    Path* _parentPath;
};

class Path : public Event {
public:
    explicit Path(core::Path* path, FuncEvent* parent);

    [[nodiscard]] core::Path* path() const { return _path; }
    [[nodiscard]] FuncEvent* fork() const { return _fork; }
    [[nodiscard]] Sequence* sequence() const { return _sequence; }
    [[nodiscard]] FuncEvent* parentFork() const { return _parent; }

    void setFaultTree(core::FaultTree*);
    void setProb(double prob);
    void setFork(FuncEvent *fork);
    void setSequence(Sequence *sequence);

    void removeFork(FuncEvent* fork);
    void removeSequence(Sequence* sequence);

    [[nodiscard]] QPoint leftConnectingPoint() const { return {0, _height / 2}; }
    [[nodiscard]] QPoint rightConnectingPoint() const { return {_width, _height / 2}; }

protected:
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;
    [[nodiscard]] QRectF boundingRect() const override;

    int _width = 100, _height = 100;

private:
    void setInfoText(QString text);

    core::Path* _path;

    FuncEvent* _fork = nullptr;
    Sequence* _sequence = nullptr;
    FuncEvent* _parent;

    QFont _info_font{"Lato Light", 18};
    QLabel* _info_label;
    QGraphicsProxyWidget _info_proxy{this};
};

} // gui

#endif //HYBRID_SOLVER_GUI_EVENT_H
