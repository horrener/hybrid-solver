//
// Created by Artour on 08.05.2022.
//

#ifndef HYBRID_SOLVER_NODE_H
#define HYBRID_SOLVER_NODE_H

#include <iostream>
#include <utility>
#include <vector>
#include <algorithm>

#include "fault_tree.h"

namespace core {

class Node {
public:
    enum Type {
        Gate,
        BasicEvent
    };
    explicit Node(Type type, std::string name) : _type(type), _name(std::move(name)) {}
    virtual ~Node() = default;
    Type type() { return _type; }
    [[nodiscard]] std::string name() const { return _name; }
    void setName(std::string name) { _name = std::move(name); }

private:
    Type _type;
    std::string _name;
};

class Gate : public Node {
public:
    enum Operator : unsigned short {
        AND,
        OR
    };

    explicit Gate(Operator _operator, std::string name) : Node(Type::Gate, std::move(name)), _operator(_operator) {}
    ~Gate() override = default;

    Operator operator_() { return _operator; }
    void setOperator(Operator operator_) { _operator = operator_; }

    bool addChild(Node *child) {
        _children.push_back(child);
        return true;
    }
    bool removeChild(Node* child) {
        auto iter = std::find(_children.begin(), _children.end(), child);
        _children.erase(iter);
        return true;
    }
    std::vector<Node *> children() { return _children; }

private:
    Operator _operator;
    std::vector<Node *> _children;
};

class BasicEvent : public Node {
public:
    explicit BasicEvent(double prob, std::string name) : Node(Type::BasicEvent, std::move(name)), _prob(prob) {}
    ~BasicEvent() override = default;

    [[nodiscard]] double prob() const { return _prob; }
    void setProb(double prob) { _prob = prob; }

private:
    double _prob;
};

class Event {
public:
    explicit Event(std::string name) : _name(std::move(name)) {}

    [[nodiscard]] std::string name() const { return _name; }
    void setName(std::string name) { _name = std::move(name); }

private:
    std::string _name;
};

class Path;

class FuncEvent : public Event {
public:
    explicit FuncEvent(std::string name) : Event(std::move(name)) {}

    void addPath(Path *path) { _paths.push_back(path); }
    void removePath(Path* path) {
        auto iter = std::find(_paths.begin(), _paths.end(), path);
        _paths.erase(iter);
    }
    [[nodiscard]] std::vector<Path *> paths() const { return _paths; }

private:
    std::vector<Path *> _paths;
};

class InitEvent : public Event {
public:
    explicit InitEvent(std::string name) : Event(std::move(name)) {}

    void setFork(FuncEvent *fork) { _fork = fork; }
    [[nodiscard]] FuncEvent *fork() const { return _fork; }

private:
    FuncEvent *_fork = nullptr;
};

class Sequence : public Event {
public:
    explicit Sequence(std::string name) : Event(std::move(name)) {}
};

class Path {
public:
    enum State {
        Success,
        Failure
    };

    Path(State state, double prob) : _state(state), _prob(prob) {}
    Path(State state, FaultTree *ft) : _state(state), _ft(ft) {}

    void setFaultTreeSavePath(std::string path)  {
        _ft_save_path = path;
    }

    void setState(State state) {
        _state = state;
    }

    void setFaultTree(FaultTree* ft) {
        delete _ft;
        _ft = ft;
        _prob = -1;
    }

    void setProb(double prob) {
        delete _ft;
        _ft = nullptr;
        _prob = prob;
    }

    void setFork(FuncEvent *fork) { _fork = fork; }
    void setSequence(Sequence *sequence) { _sequence = sequence; }

    void removeFork(FuncEvent* fork) {
        if (fork != _fork)
            return;

        _fork = nullptr;
    }
    void removeSequence(Sequence* sequence) {
        if (sequence != _sequence)
            return;

        delete _sequence;
        _sequence = nullptr;
    }

    [[nodiscard]] FuncEvent *fork() const { return _fork; }
    [[nodiscard]] Sequence *sequence() const { return _sequence; }
    [[nodiscard]] double prob() const { return _prob; }
    [[nodiscard]] FaultTree *faultTree() const { return _ft; }
    [[nodiscard]] State state() const { return _state; }
    [[nodiscard]] std::string faultTreeSavePath() const { return _ft_save_path; }

private:
    State _state;
    FuncEvent *_fork = nullptr;
    Sequence *_sequence = nullptr;
    double _prob = -1;
    FaultTree *_ft = nullptr;
    std::string _ft_save_path = "";
};

} // core

#endif//HYBRID_SOLVER_NODE_H
