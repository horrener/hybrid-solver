//
// Created by Artour on 09.05.2022.
//

#ifndef HYBRID_SOLVER__SOLVER_H
#define HYBRID_SOLVER__SOLVER_H

#include <iostream>
#include <unordered_map>
#include <vector>

namespace core {

class FaultTree;
class Gate;
class BasicEvent;
class Node;


class BDDNode {
public:
    BDDNode() = default;
    BDDNode(std::size_t var, BDDNode *high, BDDNode *low) : var(var), high(high), low(low) {}

    std::size_t var{};
    BDDNode *high{};
    BDDNode *low{};
    BDDNode *next = nullptr;
};


class Solver {
public:
    enum FTSolverType {
        BottomUp,
        BDD
    };

    double analyze(FaultTree *, FTSolverType);
    std::vector<std::vector<BasicEvent*>> findMinimalCutSets(FaultTree* ft);
    std::vector<std::vector<BasicEvent*>> find_cut_sets(FaultTree* ft);

private:
    static double analyzeBottomUp(FaultTree *);
    static double analyzeBottomUpRecursive(Gate *);

    BDDNode *analyzeBDD(FaultTree *);
    BDDNode *analyzeBDDRecursive(Node *);
    void calc_prob(BDDNode *, double &, double);
    //TODO: ACCRODING TO THIS PAPER: Fault Tree Analysis using Sylvan (multi-core BDDs)
    //MCSs FOUND PROPERLY AND THE RESULTS ALMOST THE SAME AS IN THE PAPER FOR ONE EXAMPLE
    //HOWEVER SCRAM GIVES BETTER RESULTS, FIND NEW ALGORITHM TO DETERMINE ALL MCSs
    void find_cut_sets(BDDNode*, std::vector<std::vector<BasicEvent*>>&, std::vector<BasicEvent*>&);

    BDDNode *bdd_makenode(std::size_t var, BDDNode *high, BDDNode *low);
    BDDNode *bdd_restrict(BDDNode *subtree, std::size_t var, bool val);
    BDDNode *bdd_ite(BDDNode *I, BDDNode *T, BDDNode *E);

    template<class T>
    inline void hash_combine(std::size_t &, const T &);

    template<class T, class S, class A>
    inline size_t hash(const T &, const S &, const A &);

    std::unordered_map<std::size_t, BDDNode *> bdd_table;
    std::vector<BasicEvent *> var_order;
    BDDNode bdd_true, bdd_false;
};

class FuncEvent;
class EventTree;

class ETSolver {
    using ProbTable = std::unordered_map<std::string, double>;

public:
    static ProbTable analyze(EventTree *);

private:
    static void analyze(FuncEvent *, ProbTable &, double prev_prob = 1);
};

} // core

#endif//HYBRID_SOLVER__SOLVER_H
