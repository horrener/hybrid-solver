//
// Created by Artour on 16.05.2022.
//

#ifndef HYBRID_SOLVER_GUI_FAULT_TREE_H
#define HYBRID_SOLVER_GUI_FAULT_TREE_H

#include <graphviz/gvc.h>

#include <unordered_map>

#include <QGraphicsItem>
#include <QGraphicsScene>

namespace core {
class FaultTree;
class Gate;
}

namespace gui {

class Gate;

class FaultTree {
public:
    explicit FaultTree(core::FaultTree* fault_tree, QGraphicsScene* scene);

private:
    void construct(Gate* gate);

    static QPoint parseCoords(const std::string& coords);
    void flipTree();
    void setToSceneCenter();
    void drawConnectingLines();
    void removeConnectingLines();

    Gate* _root = nullptr;
    core::FaultTree* _fault_tree;
    Agraph_t* _graph;
    GVC_t* _context;
    QGraphicsScene* _scene;

    QPointF _min, _max;

    std::unordered_map<std::string, std::pair<Agnode_s*, QGraphicsItem*>> _nodes;
};

}// namespace gui

#endif//HYBRID_SOLVER_GUI_FAULT_TREE_H
