//
// Created by Artour on 15.05.2022.
//

#include "event.h"

#include "../core/event.h"

#include <QPainter>
#include <QPainterPath>
#include <QString>

namespace gui {

Gate::Gate(core::Gate* gate, QObject *parent) : QGraphicsItem(), _gate(gate) {
    std::string operator_str = operatorStr(gate);
    _operator_label = new QLabel();
    _operator_label->setText(QString::fromStdString(operator_str));
    _operator_label->setFont(_operator_font);
    _operator_label->setAttribute(Qt::WA_TranslucentBackground);

    _operator_proxy.setWidget(_operator_label);
    _operator_proxy.setX(_box_width / 2 - _operator_label->width() / 2);
    _operator_proxy.setY(_box_height + _gate_height / 6);
    if (gate->operator_() == core::Gate::AND)
        _operator_proxy.moveBy(0, 20);

    auto gate_name = QString::fromStdString(gate->name());
    gate_name.replace('_', ' ');
    _name_label = new QLabel();
    _name_label->setText(gate_name);
    _name_label->setFont(_name_font);
    _name_label->setFixedWidth(_box_width);
    _name_label->setFixedHeight(_box_height);
    _name_label->setAttribute(Qt::WA_TranslucentBackground);
    _name_label->setAlignment(Qt::AlignVCenter | Qt::AlignHCenter);
    _name_label->setWordWrap(true);

    _name_proxy.setWidget(_name_label);
    _name_proxy.setPos(_box_width / 2 - _name_label->rect().center().x(), _box_height / 2 - _name_label->rect().center().y());
}

void Gate::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    QPainterPath path;
    path.addRect(0, 0, _box_width, _box_height);

    switch (_gate->operator_()) {
        case core::Gate::AND:
            path.moveTo(_box_width / 2 + 0, _box_height + 100);
            path.arcTo(_box_width / 2 + (-_gate_width / 2), _box_height + 0, _gate_width, _gate_height, 0, 180);
            path.closeSubpath();
            break;
        case core::Gate::OR:
            QRectF rectangle(_box_width / 2 + (-_gate_width / 2), _box_height, _gate_width, _gate_height);
            path.arcMoveTo(rectangle, 0);
            path.arcTo(rectangle, 0, 180);
            double lowerArc = 0.25;
            rectangle.setHeight(rectangle.height() * lowerArc);
            rectangle.moveTop(100 * (1 - lowerArc) + _gate_height / 2);
            path.arcMoveTo(rectangle, 0);
            path.arcTo(rectangle, 0, 180);
            path.arcMoveTo(rectangle, 90);
            path.lineTo(_box_width / 2, _gate_height);
            break;
    }

    painter->setPen(Qt::black);
    painter->drawPath(path);
}

QRectF Gate::boundingRect() const {
    return {0, 0, static_cast<qreal>(_box_width + _gate_width), static_cast<qreal>(_box_height + _gate_height)};
}

std::string Gate::operatorStr(core::Gate* gate) {
    auto operator_ = gate->operator_();
    if (operator_ == core::Gate::OR)
        return "OR";
    else if (operator_ == core::Gate::AND)
        return "AND";
    return "";
}

BasicEvent::BasicEvent(core::BasicEvent* basic_event) : _basic_event(basic_event) {
    auto gate_name = QString::fromStdString(basic_event->name());
    gate_name.replace('_', ' ');
    _name_label = new QLabel();
    _name_label->setText(gate_name);
    _name_label->setFont(_name_font);
    _name_label->setFixedWidth(_box_width);
    _name_label->setFixedHeight(_box_height);
    _name_label->setAttribute(Qt::WA_TranslucentBackground);
    _name_label->setAlignment(Qt::AlignVCenter | Qt::AlignHCenter);
    _name_label->setWordWrap(true);

    _name_proxy.setWidget(_name_label);
    _name_proxy.setPos(_box_width / 2 - _name_label->rect().center().x(), _box_height / 2 - _name_label->rect().center().y());
}

void BasicEvent::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    QPainterPath path;
    path.addRect(0, 0, _box_width, _box_height);
    path.addEllipse(QRectF(_box_width / 2 - _event_width / 2, _box_height, _event_width, _event_height));

    painter->setPen(Qt::black);
    painter->drawPath(path);
}

QRectF BasicEvent::boundingRect() const {
    return {0, 0, static_cast<qreal>(_event_width + _box_width), static_cast<qreal>(_box_height + _box_width)};
}

} // gui
