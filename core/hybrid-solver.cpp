//
// Created by Artour on 17.05.2022.
//

#include <boost/program_options.hpp>
#include <iostream>

#include "analyze.cpp"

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
                                            ("markov_chain",
                                             po::value<std::vector<std::string>>(),
                                             "Markov chain")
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

    if (!vm->count("fault_tree") and !vm->count("event_tree") and !vm->count("markov_chain")) {
        std::cerr << "No input files are given.\n\n";
        std::cerr << usage << "\n\n" << desc << "\n";
        return 1;
    }

    return 0;
}

void run_ftsolver(const po::variables_map& vm){
    std::vector<std::string> fts, ets, mcs;

    if (vm.count("fault_tree")) {
        fts = vm["fault_tree"].as<std::vector<std::string>>();
    }

    if (vm.count("event_tree")) {
        ets = vm["event_tree"].as<std::vector<std::string>>();
    }

    if (vm.count("markov_chain")) {
        mcs = vm["markov_chain"].as<std::vector<std::string>>();
    }

    bool bdd = false;
    if (vm.count("BDD"))
        bdd = true;

    core::analyze_ft(fts, bdd);
    core::analyze_et(ets);
    core::analyze_mc(mcs);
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