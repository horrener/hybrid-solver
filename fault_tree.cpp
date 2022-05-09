//
// Created by Artour on 08.05.2022.
//

#include "fault_tree.h"
#include "event.h"


void FaultTree::setRoot(Gate *gate) {
    _root = gate;
}

bool FaultTree::connectNodes(Gate *src, Node *end) {
    src->addChild(end);
    return true;
}
