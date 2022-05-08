//
// Created by Artour on 08.05.2022.
//

#ifndef HYBRID_SOLVER_FAULT_TREE_H
#define HYBRID_SOLVER_FAULT_TREE_H

#include <iostream>
#include <utility>

#include "event.h"

class FaultTree {
public:
    explicit FaultTree(std::string name, Node* root = nullptr) : _name(std::move(name)), _root(root) {}

    static bool connectNodes(Gate* src, Node* end) {
        src->addChild(end);
        return true;
    }

    void setRoot(Gate* gate) { _root = gate; }

private:
    std::string _name;
    Node* _root;
};


#endif //HYBRID_SOLVER_FAULT_TREE_H
