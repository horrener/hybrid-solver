//
// Created by Artour on 11.05.2022.
//

#ifndef HYBRID_SOLVER__EVENT_TREE_H
#define HYBRID_SOLVER__EVENT_TREE_H

#include <iostream>
#include <utility>

#include "event.h"

namespace core {

class EventTree {
public:
    EventTree(std::string name, InitEvent *init_event) : _name(std::move(name)), _init_event(init_event) {}

    [[nodiscard]] InitEvent *initEvent() const { return _init_event; }
    [[nodiscard]] std::string name() const { return _name; }
    void setName(const std::string& name) { _name = name; }

private:
    std::string _name;
    InitEvent *_init_event;
};

} // core

#endif//HYBRID_SOLVER__EVENT_TREE_H
