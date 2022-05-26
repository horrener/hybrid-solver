//
// Created by Artour on 08.05.2022.
//

#ifndef HYBRID_SOLVER_FAULT_TREE_H
#define HYBRID_SOLVER_FAULT_TREE_H

#include <iostream>
#include <utility>

namespace core {

class Node;
class Gate;

class FaultTree {
public:
    explicit FaultTree(std::string name, Gate *root = nullptr) : _name(std::move(name)), _root(root) {}

    static bool connectNodes(Gate *src, Node *end);

    void setRoot(Gate *gate) { _root = gate; }
    Gate *root() { return _root; }
    [[nodiscard]] std::string name() const { return _name; }
    void setName(std::string name) { _name = std::move(name); }

private:
    std::string _name;
    Gate *_root;
};

} // core

#endif //HYBRID_SOLVER_FAULT_TREE_H
