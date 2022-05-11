//
// Created by Artour on 08.05.2022.
//

#ifndef HYBRID_SOLVER_NODE_H
#define HYBRID_SOLVER_NODE_H

#include <iostream>
#include <utility>
#include <vector>

class Node {
public:
    enum Type {
        Gate,
        BasicEvent
    };
    explicit Node(Type type) : _type(type) {}
    virtual ~Node() = default;
    Type type() { return _type; }

private:
    Type _type;
};

class Gate : public Node {
public:
    enum Operator {
        AND,
        OR
    };

    explicit Gate(Operator _operator) : Node(Type::Gate), _operator(_operator) {}
    ~Gate() override = default;

    Operator operator_() { return _operator; }
    bool addChild(Node* child) {
        _children.push_back(child);
        return true;
    }
    std::vector<Node*> children() { return _children; }

private:
    Operator _operator;
    std::vector<Node*> _children;
};

class BasicEvent : public Node {
public:
    explicit BasicEvent(double prob) : Node(Type::BasicEvent), _prob(prob) {}
    ~BasicEvent() override = default;

    [[nodiscard]] double prob() const { return _prob; }

private:
    double _prob;
};

class Event {
public:
    explicit Event(std::string name) : _name(std::move(name)) {}

private:
    std::string _name;
};

class Path;

class FuncEvent : public Event {
public:
    explicit FuncEvent(std::string name) : Event(std::move(name)) {}

    void addPath(Path* path) { paths.push_back(path); }

private:
    std::vector<Path*> paths;
};

class InitEvent : public Event {
public:
    explicit InitEvent(std::string name) : Event(std::move(name)) {}

private:
    FuncEvent* fork = nullptr;
};

class Sequence {
public:
    explicit Sequence(std::string name) : _name(std::move(name)) {}

private:
    std::string _name;
};

class Path {
public:
    enum State {
        Success,
        Failure
    };

    explicit Path(State state) : _state(state) {}

    void setProb(double prob) { _prob = prob; }

private:
    State _state;
    FuncEvent* _fork = nullptr;
    Sequence* _sequence = nullptr;
    double _prob = -1;
};

#endif//HYBRID_SOLVER_NODE_H
