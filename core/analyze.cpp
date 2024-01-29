#include "event_tree.h"
#include "markov_chain.h"
#include "parser.h"
#include "solver.h"

namespace core {

void analyze_mc(const std::vector<std::string>& mcs) {
    for (const auto &mc_: mcs) {
        std::string error;
        auto mc = Parser::openMarkovChain(mc_.data(), error);
        if (!mc) {
            std::cout << error << std::endl;
            continue;
        }

        mc->canonical_form();
    }
}

void analyze_ft(const std::vector<std::string> &fts, bool bdd = false) {
    for (const auto &ft_: fts) {
        std::string error;
        auto ft = Parser::openFaultTree(ft_.data(), error);
        if (!ft) {
            std::cout << error << std::endl;
            continue;
        }

        Solver solver;
        if (bdd) {
            double prob = solver.analyze(ft, Solver::FTSolverType::BDD);
            std::cout << "Probability (BDD method) of " << ft->name() << ": " << 1 - prob << std::endl;

            auto minimalCutSets = solver.findMinimalCutSets(ft);

            // TODO: display mcs in gui
            // TODO: and it's a good idea to show it in a fancy html doc as well
            std::cout << "Minimal cut sets:\n";
            for (int i = 0; i < minimalCutSets.size(); i++) {
                std::cout << i + 1 << ". ";
                for (const auto &basic_event: minimalCutSets[i])
                    std::cout << basic_event->name() << " ";
                std::cout << "\n";
            }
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