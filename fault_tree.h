//
// Created by Artour on 08.05.2022.
//

#ifndef HYBRID_SOLVER_FAULT_TREE_H
#define HYBRID_SOLVER_FAULT_TREE_H

#include <iostream>
#include <utility>

class Node;
class Gate;

class FaultTree {
public:
    explicit FaultTree(std::string name, Node* root = nullptr) : _name(std::move(name)), _root(root) {}

    static bool connectNodes(Gate* src, Node* end);

    void setRoot(Gate* gate);

private:
    std::string _name;
    Node* _root;
};


#endif //HYBRID_SOLVER_FAULT_TREE_H
