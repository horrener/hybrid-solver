//
// Created by Artour on 16.05.2022.
//

#include "../core/fault_tree.h"
#include "../core/event.h"

#include "fault_tree.h"
#include "event.h"

#include <iostream>
#include <sstream>

#include <QGraphicsLineItem>

namespace gui {

FaultTree::FaultTree(core::FaultTree* fault_tree, QGraphicsScene* scene)
    : _fault_tree(fault_tree), _context(gvContext()), _scene(scene),
      _graph(agopen(fault_tree->name().data(), Agdirected, nullptr)),
      _min(_scene->sceneRect().width() + 100, _scene->sceneRect().height() + 100), _max(-1, -1)
{
    auto root = fault_tree->root();
    _root = new Gate(root);
    _scene->addItem(_root);
    _nodes[root->name()] = std::make_pair(agnode(_graph, root->name().data(), 1), _root);
    agsafeset(_nodes[root->name()].first, (char*)"width", (char*)"5", (char*)"");
    agsafeset(_nodes[root->name()].first, (char*)"height", (char*)"5", (char*)"");
    construct(_root);

    gvFreeLayout(_context, _graph);
    std::string engine_name = "dot";
    gvLayout(_context, _graph, engine_name.data());
    gvRender(_context, _graph, engine_name.data(), nullptr);

    flipTree();
    setToSceneCenter();
    drawConnectingLines();
}

void FaultTree::construct(Gate* gate__) {
    auto gate_ = gate__->gate();
    auto children = gate_->children();
    for (auto child : children)
    {
        QGraphicsItem* node = nullptr;
        if (auto gate = dynamic_cast<core::Gate*>(child))
        {
            node = new Gate(gate);
            gate__->addChild(node);
        }
        else if (auto basic_event = dynamic_cast<core::BasicEvent*>(child))
        {
            node = new BasicEvent(basic_event);
            gate__->addChild(node);
        }

        _scene->addItem(node);
        _nodes[child->name()] = std::make_pair(agnode(_graph, child->name().data(), 1), node);
        agsafeset(_nodes[child->name()].first, (char*)"width", (char*)"5", (char*)"");
        agsafeset(_nodes[child->name()].first, (char*)"height", (char*)"5", (char*)"");
        std::string simple_name = "xd";
        agedge(_graph, _nodes[gate_->name()].first, _nodes[child->name()].first, simple_name.data(), 1);
    }

    for (auto child : gate__->children())
    {
        if (auto gate = dynamic_cast<Gate*>(child))
        {
            construct(gate);
        }
    }
}

QPoint FaultTree::parseCoords(const std::string& coords) {
    std::stringstream stream(coords);
    std::string segment;
    QPoint pos;
    std::getline(stream, segment, ',');
    pos.setX(std::stoi(segment));

    std::getline(stream, segment, ',');
    pos.setY(std::stoi(segment));
    return pos;
}

void FaultTree::flipTree() {
    for (const auto& pair : _nodes) {
        std::string pos_str = agget(pair.second.first, (char*)"pos");

        auto node = pair.second.second;
        auto coords = parseCoords(pos_str);
        coords.setY(_scene->sceneRect().height() - coords.y());
        node->setPos(coords);
    }
}

void FaultTree::setToSceneCenter() {
    for (const auto& pair : _nodes) {
        auto node = pair.second.second;

        double x = node->pos().x();
        double y = node->pos().y();

        if (x > _max.x())
            _max.setX(x);
        if (x < _min.x())
            _min.setX(x);

        if (y > _max.y())
            _max.setY(y);
        if (y < _min.y())
            _min.setY(y);
    }

    QPointF current_tree_center((_max.x() + _min.x()) / 2, (_max.y() + _min.y()) / 2);
    double delta_x = _scene->sceneRect().center().x() - current_tree_center.x();
    double delta_y = _scene->sceneRect().center().y() - current_tree_center.y();

    for (const auto& pair : _nodes) {
        auto node = pair.second.second;
        node->moveBy(delta_x, delta_y);
    }
}

void FaultTree::drawConnectingLines() {
    for (const auto& pair : _nodes) {
        auto gate = dynamic_cast<Gate*>(pair.second.second);
        if (!gate)
            continue;

        auto children = gate->children();
        for (auto child : children) {
            QPointF child_connect_top_point;
            if (auto gate_ = dynamic_cast<Gate*>(child))
                child_connect_top_point = gate_->mapToScene(gate_->topConnectPoint());
            else if (auto basic_event = dynamic_cast<BasicEvent*>(child))
                child_connect_top_point = basic_event->mapToScene(basic_event->topConnectPoint());
            else
                continue;

            auto gate_point = gate->mapToScene(gate->bottomConnectPoint());
            auto line = new QGraphicsLineItem(gate_point.x(), gate_point.y(), child_connect_top_point.x(), child_connect_top_point.y());
            line->setPen(QPen(Qt::black));
            _scene->addItem(line);
        }
    }
}

void FaultTree::removeConnectingLines() {
    auto items = _scene->items();
    for (auto item : items) {
        auto line = dynamic_cast<QGraphicsLineItem*>(item);
        if (!line)
            continue;

        _scene->removeItem(line);
    }
}

}// namespace gui