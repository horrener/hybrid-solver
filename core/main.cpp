//
// Created by Artour on 07.05.2022.
//

#include <iostream>

#include "parser.h"
#include "fault_tree.h"
#include "solver.h"

int main() {
    using namespace core;
    auto ft = Parser::toFaultTree("../examples/charging.xml");
    Solver solver;
    double bdd_prob = solver.analyze(ft, Solver::FTSolverType::BDD);
    double bu_prob = solver.analyze(ft, Solver::FTSolverType::BottomUp);
    std::cout << "prob by bdd: " << 1 - bdd_prob << std::endl;
    std::cout << "prob by bottom up: " << bu_prob << std::endl;

   /* auto et = Parser::toEventTree("../AutonomousWarehouseRobotMission.xml");
    ETSolver solver;
    auto table = ETSolver::analyze(et);
    for (const auto& it : table)
        std::cout << it.first << " " << it.second << std::endl;
    return 0;*/
}