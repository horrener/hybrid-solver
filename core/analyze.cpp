#include "fault_tree.h"
#include "event_tree.h"
#include "parser.h"
#include "solver.h"

namespace core {

void analyze_ft(const std::vector<std::string> &fts, bool bdd = false) {
    for (const auto &i: fts) {
        std::string error;
        auto ft = Parser::openFaultTree(i.data(), error);
        if (!ft) {
            std::cout << error << std::endl;
            continue;
        }

        Solver solver;
        if (bdd) {
            double prob = solver.analyze(ft, Solver::FTSolverType::BDD);
            std::cout << "Probability (BDD method) of " << ft->name() << ": " << 1 - prob << std::endl;

            /*auto MCSs = solver.findMCS(ft);
            double prob_ = 0;
            for (const auto& mcs : MCSs) {
                double tmp = 1;
                for (auto basic_event : mcs) {
                    tmp *= basic_event->prob();
                }
                std::cout << tmp << std::endl;
                prob_ += tmp;
            }
            std::cout << prob_ << std::endl;*/
        } else {
            double prob = solver.analyze(ft, Solver::FTSolverType::BottomUp);
            std::cout << "Probability (BottomUp method) of " << ft->name() << ": " << prob << std::endl;
        }
        std::cout << std::endl;
    }
}

void analyze_et(const std::vector<std::string> &ets) {
    for (const auto &i: ets) {
        std::string error;
        auto et = Parser::openEventTree(i.data(), error);
        if (!et) {
            std::cout << error << std::endl;
            continue;
        }

        auto table = ETSolver::analyze(et);

        std::cout << "Probabilities:\n";
        for (const auto &it: table)
            std::cout << it.first << " " << it.second << std::endl;
    }
}

}