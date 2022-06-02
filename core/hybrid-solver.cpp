//
// Created by Artour on 17.05.2022.
//

#include <boost/program_options.hpp>
#include <fstream>
#include <iostream>
#include <chrono>

#include "parser.h"
#include "solver.h"
#include "fault_tree.h"
#include "event_tree.h"

namespace po = boost::program_options;

po::options_description construct_options(){
    po::options_description desc("Options");

    desc.add_options()
            ("help", "Display this message")
                    ("version", "Display version information")
                            ("fault_tree",
                             po::value<std::vector<std::string>>(),
                             "Fault tree")
                                    ("event_tree",
                                     po::value<std::vector<std::string>>(),
                                     "Event tree")
                                            ("BDD",
                                             po::value<bool>(),
                                             "To use binary decision diagram method")
                                                    ("output_file",
                                                     po::value<bool>(),
                                                             "File to write results in");

    return desc;
}

int parse_arguments(int argc, char* argv[], po::variables_map* vm){
    std::string usage = "Usage: ftsolver [options] input-files";

    po::options_description desc = construct_options();

    try {
        po::store(po::parse_command_line(argc, argv, desc), *vm);
    } catch (std::exception& err) {
        std::cerr << "Option error: " << err.what() << "\n\n"
                  << usage << "\n\n"
                  << desc << std::endl;
        return 1;
    }

    /*po::options_description options("All options with positional input files.");
    options.add(desc).add_options()("fault_tree",
                                    po::value<std::vector<std::string>>(),
                                    "Fault tree")
                                    ("event_tree",
                                     po::value<std::vector<std::string>>(),
                                     "Event tree");

    po::positional_options_description p;
    p.add("fault_tree", -1);
    p.add("event_tree", -1);

    po::store(po::command_line_parser(argc, argv).options(options).positional(p).run(), *vm);*/
    po::notify(*vm);

    if (vm->count("help")) {
        std::cout << usage << "\n\n" << desc << "\n";
        return -1;
    }

    if (vm->count("version")) {
        std::cout << "TEST_VERSION\n\n";
        return -1;
    }

    if (!vm->count("fault_tree") and !vm->count("event_tree")) {
        std::cerr << "No input files are given.\n\n";
        std::cerr << usage << "\n\n" << desc << "\n";
        return 1;
    }

    return 0;
}

void analyze(const std::vector<std::string>& fts, const std::vector<std::string>& ets, bool bdd = false){
    for (const auto & i : fts) {
        using namespace core;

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

    for (const auto & i : ets) {
        using namespace core;

        std::string error;
        auto et = Parser::openEventTree(i.data(), error);
        if (!et) {
            std::cout << error << std::endl;
            continue;
        }

        auto table = ETSolver::analyze(et);

        std::cout << "Probabilities:\n";
        for (const auto& it : table)
            std::cout << it.first << " " << it.second << std::endl;
    }
}

void run_ftsolver(const po::variables_map& vm){
    std::vector<std::string> fts, ets;

    if (vm.count("fault_tree")) {
        fts = vm["fault_tree"].as<std::vector<std::string>>();
    }

    if (vm.count("event_tree")) {
        ets = vm["event_tree"].as<std::vector<std::string>>();
    }

    bool bdd = false;
    if (vm.count("BDD"))
        bdd = true;

    analyze(fts, ets, bdd);
}

int main(int argc, char* argv[]) {
    po::variables_map vm;
    int ret = parse_arguments(argc, argv, &vm);
    if (ret == 1)
        return 1;

    if (ret == 0)
        run_ftsolver(vm);

    return 0;
}