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

            // sort cut_sets by their size ascending to make intersection retrieval much easier
            auto cut_sets = solver.find_cut_sets(ft);
            for (int i = 0; i < cut_sets.size(); i++)
                for (int j = i + 1; j < cut_sets.size(); j++) {
                    if (cut_sets[i].size() > cut_sets[j].size()) {
                        auto temp = cut_sets[i];
                        cut_sets[i] = cut_sets[j];
                        cut_sets[j] = temp;
                    }
                }

            // 0 - not mcs, 1 - mcs
            std::vector<int> mask(cut_sets.size(), 0);
            std::vector<std::vector<BasicEvent*>> minimal_cut_sets;
            for (int i = 0; i < cut_sets.size(); i++) {
                // if we know that cut set is not mcs then there's no reason to consider it
                if (mask[i] == 1)
                    continue;

                for (int j = i + 1; j < cut_sets.size(); j++) {
                    // if two different cut sets have same size => one cannot be subset of another
                    if (cut_sets[i].size() == cut_sets[j].size())
                        continue;
                    auto compare_pointers = [](BasicEvent* p1, BasicEvent* p2) { return (p1 < p2); };
                    std::sort(cut_sets[i].begin(), cut_sets[i].end(), compare_pointers);
                    std::sort(cut_sets[j].begin(), cut_sets[j].end(), compare_pointers);
                    std::vector<BasicEvent*> intersection;
                    std::set_intersection(cut_sets[i].begin(), cut_sets[i].end(),
                                          cut_sets[j].begin(), cut_sets[j].end(),
                                          std::back_inserter(intersection));
                    // if intersection size is equal to size of the smallest of two cut sets then the smallest is mcs and the another definitely is not mcs
                    if (intersection.size() == cut_sets[i].size())
                        mask[j] = 1;
                }
            }
            for (int i = 0; i < mask.size(); i++)
                if (mask[i] == 0)
                    minimal_cut_sets.push_back(cut_sets[i]);
            // TODO: display mcs in gui
            // TODO: and it's a good idea to show it in a fancy html doc as well
            std::cout << "Minimal cut sets:\n";
            for (int i = 0; i < minimal_cut_sets.size(); i++) {
                std::cout << i + 1 << ". ";
                for (const auto &basic_event: minimal_cut_sets[i])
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