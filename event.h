//
// Created by Artour on 08.05.2022.
//

#ifndef HYBRID_SOLVER_NODE_H
#define HYBRID_SOLVER_NODE_H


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

private:
    Operator _operator;
};

class BasicEvent : public Node {
public:
    explicit BasicEvent(double prob) : Node(Type::BasicEvent), _prob(prob) {}
    ~BasicEvent() override = default;

    [[nodiscard]] double prob() const { return _prob; }

private:
    double _prob;
};

#endif//HYBRID_SOLVER_NODE_H
