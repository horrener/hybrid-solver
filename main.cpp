//
// Created by Artour on 07.05.2022.
//

#include <iostream>

#include "parser.h"
#include "fault_tree.h"
#include "solver.h"

int main() {
    auto ft = Parser::to_ft("../b50g50.xml");
    Solver solver;
    double prob = solver.analyze(ft, Solver::FTSolverType::BottomUp);
    std::cout << prob;
    return 0;
}