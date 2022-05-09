//
// Created by Artour on 09.05.2022.
//

#include "solver.h"
#include "event.h"
#include "fault_tree.h"

#include <iostream>


double Solver::analyze(FaultTree *ft, Solver::FTSolverType solver_type) {
    if (solver_type == FTSolverType::BottomUp) {
        return analyzeBottomUp(ft);
    }
    else if (solver_type == FTSolverType::BDD) {

    }

    std::cout << "Не установлен метод расчета!\n";
    return -1;
}

double Solver::analyzeBottomUp(FaultTree *ft) {
    Gate* root = ft->root();
    return analyzeBottomUpRecursive(root);
}

double Solver::analyzeBottomUpRecursive(Gate *gate) {
    auto children = gate->children();
    double prob;

    switch (gate->operator_()) {
        case Gate::Operator::OR:
            prob = 0;
            break;
        case Gate::AND:
            prob = 1;
            break;
        default:
            std::cout << "Неправильный оператор!\n";
            return -1;
    }

    for (auto child : children) {
        double intermediate_prob;
        if (auto gate_ = dynamic_cast<Gate*>(child)) {
            intermediate_prob = analyzeBottomUpRecursive(gate_);
        } else if (auto basic_event = dynamic_cast<BasicEvent*>(child)) {
            intermediate_prob = basic_event->prob();
        } else {
            std::cout << "неизвестный тип\n";
            return -1;
        }

        switch (gate->operator_()) {
            case Gate::Operator::OR:
                prob = (prob + intermediate_prob - intermediate_prob * prob);
                break;
            case Gate::Operator::AND:
                prob *= intermediate_prob;
                break;
            default:
                std::cout << "Неправильный оператор!\n";
                return -1;
        }
    }
    return prob;
}
