//
// Created by Artour on 15.05.2022.
//

#include "event.h"

#include "../core/event.h"

#include <QPainter>
#include <QPainterPath>
#include <QString>

#include <utility>
#include <sstream>

namespace gui {

Gate::Gate(core::Gate* gate, Gate* parent_, QObject *parent) : Node(gate, parent_), _gate(gate) {
    _operator_label = new QLabel();
    _operator_label->setFont(_operator_font);
    _operator_label->setAttribute(Qt::WA_TranslucentBackground);

    _operator_proxy.setWidget(_operator_label);
    setOperator(_gate->operator_());
}

void Gate::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    QPainterPath rect_path, operator_path;
    rect_path.addRect(0, 0, _box_width, _box_height);

    QColor operator_color;
    switch (_gate->operator_()) {
        case core::Gate::AND:
            operator_path.moveTo(_box_width / 2 + 0, _box_height + 100);
            operator_path.arcTo(_box_width / 2 + (-_gate_width / 2), _box_height + 0, _gate_width, _gate_height, 0, 180);
            operator_path.closeSubpath();
            operator_color.setRgb(88, 214, 141);
            break;
        case core::Gate::OR:
            QRectF rectangle(_box_width / 2 + (-_gate_width / 2), _box_height, _gate_width, _gate_height);
            operator_path.arcMoveTo(rectangle, 0);
            operator_path.arcTo(rectangle, 0, 180);
            double lowerArc = 0.25;
            rectangle.setHeight(rectangle.height() * lowerArc);
            rectangle.moveTop(100 * (1 - lowerArc) + _gate_height / 2);
            operator_path.arcMoveTo(rectangle, 0);
            operator_path.arcTo(rectangle, 0, 180);
            operator_path.arcMoveTo(rectangle, 90);
            operator_path.closeSubpath();
            operator_path.lineTo(_box_width / 2, _gate_height);
            operator_color.setRgb(245, 183, 177);
            break;
    }

    painter->setPen(Qt::black);
    if (this->selected())
        painter->setPen(QPen(Qt::red, 2));

    painter->fillPath(rect_path, QBrush(QColor::fromRgb(133, 193, 233)));
    painter->fillPath(operator_path, QBrush(operator_color));

    painter->drawPath(rect_path);
    painter->drawPath(operator_path);
}

QRectF Gate::boundingRect() const {
    return {0, 0, static_cast<qreal>(_box_width), static_cast<qreal>(_box_height + _gate_height / 2)};
}

std::string Gate::operatorStr(core::Gate* gate) {
    auto operator_ = gate->operator_();
    if (operator_ == core::Gate::OR)
    return QObject::tr("OR").toStdString();
    else if (operator_ == core::Gate::AND)
        return QObject::tr("AND").toStdString();
    return "";
}

void Gate::setOperator(unsigned short operator_) {
    _gate->setOperator((core::Gate::Operator)operator_);

    auto operator_str = QString::fromStdString(operatorStr(_gate));
    setOperatorText(operator_str);
}

void Gate::setOperatorText(const QString &text) {
    _operator_label->setText(text);
    _operator_label->adjustSize();

    _operator_proxy.setX(_box_width / 2 - _operator_label->width() / 2);
    _operator_proxy.setY(_box_height + _gate_height / 6);
    if (_gate->operator_() == core::Gate::AND)
        _operator_proxy.moveBy(0, 20);
}

void Gate::removeChild(Node *child) {
    auto iter = std::find(_children.begin(), _children.end(), child);
    _children.erase(iter);
    _gate->removeChild(child->node());
}

void Gate::addChild(Node *child, bool newly) {
    _children.push_back(child);

    if (newly)
        _gate->addChild(child->node());
}

BasicEvent::BasicEvent(core::BasicEvent* basic_event, Gate* parent) : _basic_event(basic_event), Node(basic_event, parent) {
    _prob_label = new QLabel();
    _prob_label->setFont(_prob_font);
    _prob_label->setFixedWidth(_box_width);
    _prob_label->setAttribute(Qt::WA_TranslucentBackground);
    _prob_label->setAlignment(Qt::AlignVCenter | Qt::AlignHCenter);

    _prob_proxy.setWidget(_prob_label);
    setProb(basic_event->prob());
}

void BasicEvent::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    QPainterPath rect_path, ellipse_path;
    rect_path.addRect(0, 0, _box_width, _box_height);
    ellipse_path.addEllipse(QRectF(_box_width / 2 - _event_width / 2, _box_height, _event_width, _event_height));

    QPen pen;
    if (this->selected()){
        pen.setColor(Qt::red);
        pen.setWidth(2);
    }
    else
        pen.setColor(Qt::black);

    painter->setPen(pen);
    painter->fillPath(rect_path, QBrush(QColor::fromRgb(133, 193, 233)));
    painter->fillPath(ellipse_path, QBrush(QColor::fromRgb(247, 157, 103)));

    painter->drawPath(rect_path);
    painter->drawPath(ellipse_path);
}

QRectF BasicEvent::boundingRect() const {
    return {0, 0, static_cast<qreal>(_box_width), static_cast<qreal>(_box_height + _event_height)};
}

void BasicEvent::setProb(double prob) {
    _basic_event->setProb(prob);

    std::ostringstream streamObj;
    streamObj << prob;
    setProbText(QString::fromStdString(streamObj.str()));
}

void BasicEvent::setProbText(const QString &text) {
    _prob_label->setText(text);
    _prob_label->adjustSize();
    _prob_proxy.setPos(_box_width / 2 - _prob_label->rect().center().x(), _box_height + _event_height + _prob_label->rect().center().y());
}

Node::Node(core::Node* node, Gate* parent) : _selected(false), _node(node), _parent(parent) {
    auto gate_name = QString::fromStdString(node->name());
    gate_name.replace('_', ' ');
    _name_label = new QLabel();
    _name_label->setFont(_name_font);
    _name_label->setFixedWidth(_box_width);
    _name_label->setFixedHeight(_box_height);
    _name_label->setAttribute(Qt::WA_TranslucentBackground);
    _name_label->setAlignment(Qt::AlignVCenter | Qt::AlignHCenter);
    _name_label->setWordWrap(true);

    _name_proxy.setWidget(_name_label);
    setNameLabel(gate_name);
}

void Node::setName(const std::string& name) {
    _node->setName(name);
    setNameLabel(QString::fromStdString(name));
}

void Node::setNameLabel(QString text) {
    text.replace('_', ' ');
    _name_label->setText(text);
    _name_label->adjustSize();
    _name_proxy.setPos(_box_width / 2 - _name_label->rect().center().x(), _box_height / 2 - _name_label->rect().center().y());
}

void RectEvent::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    QPen pen;
    pen.setColor(Qt::black);
    if (selected()) {
        pen.setColor(Qt::red);
        pen.setWidth(2);
    }

    painter->setPen(pen);

    QColor color;
    if (auto initEvent = dynamic_cast<InitEvent*>(this))
        color.setRgb(210, 180, 222);
    if (auto sequence = dynamic_cast<Sequence*>(this))
        color.setRgb(125, 206, 160);

    painter->fillRect(boundingRect(), QBrush(color));
    painter->drawRect(boundingRect());
}

QRectF RectEvent::boundingRect() const {
    return {0, 0, static_cast<qreal>(_rect_width), static_cast<qreal>(_rect_height)};
}

RectEvent::RectEvent(core::Event *event) : NamedEvent(event) {
    _name_label->setFixedWidth(_rect_width);
    _name_label->setFixedHeight(_rect_height);

    setNameText(QString::fromStdString(event->name()));
}

void RectEvent::updateLabelPos() {
    _name_proxy.setPos(_rect_width / 2 - _name_label->rect().center().x(), _rect_height / 2 - _name_label->rect().center().y());
}

QRectF FuncEvent::boundingRect() const {
    return {0, 0, static_cast<qreal>(_triangle_width + _rect_width), static_cast<qreal>(_rect_height)};
}

void FuncEvent::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    QPainterPath path(QPoint(0, 0));
    path.lineTo(_rect_width, 0);
    path.lineTo(_rect_width + _triangle_width, _rect_height / 2);
    path.lineTo(_rect_width, _rect_height);
    path.lineTo(0, _rect_height);
    path.lineTo(0, 0);

    QPen pen;
    pen.setColor(Qt::black);
    if (selected()) {
        pen.setColor(Qt::red);
        pen.setWidth(2);
    }
    painter->setPen(pen);

    painter->fillPath(path, QBrush(QColor::fromRgb(69, 179, 157)));
    painter->drawPath(path);
}

FuncEvent::FuncEvent(core::FuncEvent *funcEvent, Path* parent)
    : _funcEvent(funcEvent), NamedEvent(funcEvent), _parentPath(parent)
{
    _name_label->setFixedWidth(_rect_width + _triangle_width + _triangle_width);
    _name_label->setFixedHeight(_rect_height);

    setNameText(QString::fromStdString(funcEvent->name()));
}

void FuncEvent::addPath(Path *path, bool newly) {
    _paths.push_back(path);

    if (newly)
        _funcEvent->addPath(path->path());
}

void FuncEvent::removePath(Path *path) {
    auto iter = std::find(_paths.begin(), _paths.end(), path);
    _paths.erase(iter);
    _funcEvent->removePath(path->path());
}

void FuncEvent::updateLabelPos() {
    _name_proxy.setPos((_rect_width + _triangle_width) / 2 - _name_label->rect().center().x(), _rect_height / 2 - _name_label->rect().center().y());
}

Path* FuncEvent::successPath() const {
    for (auto path : paths())
        if (path->path()->state() == core::Path::Success)
            return path;
    return nullptr;
}

Path* FuncEvent::failurePath() const {
    for (auto path : paths())
        if (path->path()->state() == core::Path::Failure)
            return path;
    return nullptr;
}

Path::Path(core::Path* path, FuncEvent* parent) : Event(), _path(path), _parent(parent) {
    _info_label = new QLabel();
    _info_label->setFont(_info_font);
    _info_label->setFixedWidth(300);
    _info_label->setAttribute(Qt::WA_TranslucentBackground);
    _info_label->setAlignment(Qt::AlignVCenter | Qt::AlignHCenter);

    _info_proxy.setWidget(_info_label);

    if (path->prob() != -1)
        this->setProb(path->prob());
    else if (path->faultTree())
        this->setFaultTree(path->faultTree());
}

QRectF Path::boundingRect() const {
    return {0, 0, static_cast<qreal>(_width), static_cast<qreal>(_height) };
}

void Path::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    QPainterPath path;

    if (_path->faultTree()) {
        path.moveTo(0, _height / 2);
        path.lineTo(_width / 2, 0);
        path.lineTo(_width, _height / 2);
        path.lineTo(_width / 2, _height);
        path.lineTo(0, _height / 2);
    } else if (_path->prob() >= 0) {
        path.addEllipse(0, 0, _width, _height);
    }

    QPen pen;
    pen.setColor(Qt::black);
    if (selected()) {
        pen.setColor(Qt::red);
        pen.setWidth(2);
    }

    painter->setPen(pen);
    painter->fillPath(path, QBrush(QColor::fromRgb(174, 214, 241)));
    painter->drawPath(path);
}

void Path::setProb(double prob) {
    _path->setProb(prob);

    std::ostringstream streamObj;
    streamObj << prob;
    setInfoText(QString::fromStdString(streamObj.str()));
}

void Path::setFaultTree(core::FaultTree *ft) {
    _path->setFaultTree(ft);

    setInfoText(QString::fromStdString(ft->name()));
}

void Path::removeFork(FuncEvent *fork) {
    if (fork != _fork)
        return;

    _path->removeFork(fork->fork());
    _fork = nullptr;
}

void Path::removeSequence(Sequence *sequence) {
    if (sequence != _sequence)
        return;

    _path->removeSequence(sequence->sequence());
    _sequence = nullptr;
}

void Path::setFork(FuncEvent *fork) {
    _fork = fork;
    _path->setFork(fork->fork());
}

void Path::setSequence(Sequence *sequence) {
    _sequence = sequence;
    _path->setSequence(sequence->sequence());
}

void Path::setInfoText(QString text) {
    text.replace('_', ' ');
    _info_label->setText(text);
    _info_label->adjustSize();
    _info_proxy.setPos(_width / 2 - _info_label->rect().center().x(), -_info_label->rect().height() - 20);
}

QString NamedEvent::name() const {
    return QString::fromStdString(_event->name());
}

void NamedEvent::setName(const QString& name) {
    _event->setName(name.toStdString());
    this->setNameText(name);
}

NamedEvent::NamedEvent(core::Event *event) : Event(), _event(event) {
    _name_label = new QLabel();
    _name_label->setFont(_name_font);

    _name_label->setAttribute(Qt::WA_TranslucentBackground);
    _name_label->setAlignment(Qt::AlignVCenter | Qt::AlignHCenter);
    _name_label->setWordWrap(true);

    _name_proxy.setWidget(_name_label);
}

void NamedEvent::setNameText(QString text) {
    text.replace('_', ' ');
    _name_label->setText(text);
    _name_label->adjustSize();
    this->updateLabelPos();
}

InitEvent::InitEvent(core::InitEvent *initEvent) : _initEvent(initEvent), RectEvent(initEvent) {

}

void InitEvent::setFork(FuncEvent* fork) {
   _initEvent->setFork(fork->fork());
   _fork = fork;
}

Sequence::Sequence(core::Sequence *sequence, Path* path) : _sequence(sequence), RectEvent(sequence), _parentPath(path) {

}

} // gui

