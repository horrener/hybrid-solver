//
// Created by Artour on 16.05.2022.
//

#include "../core/fault_tree.h"
#include "../core/event.h"

#include "fault_tree.h"
#include "event.h"

#include <iostream>
#include <sstream>

namespace gui {

FaultTree::FaultTree(core::FaultTree* fault_tree, QGraphicsScene* scene)
    : _fault_tree(fault_tree), _context(gvContext()), _scene(scene),
      _graph(agopen(fault_tree->name().data(), Agdirected, nullptr))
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

    for (const auto& pair : _nodes) {
        std::string attr = "pos";
        std::string pos_str = agget(pair.second.first, attr.data());
        std::cout << pos_str << std::endl;

        std::stringstream stream(pos_str);
        std::string segment;
        QPoint pos;
        std::getline(stream, segment, ',');
        pos.setX(std::stoi(segment));

        std::getline(stream, segment, ',');
        pos.setY(std::stoi(segment));
        std::cout << pos.x() << " " << pos.y() << std::endl;

        auto node = pair.second.second;
        node->setPos(pos);
    }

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
}// namespace gui