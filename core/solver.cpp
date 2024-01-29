//
// Created by Artour on 09.05.2022.
//

#include "solver.h"
#include "event.h"
#include "fault_tree.h"
#include "event_tree.h"

#include <algorithm>

namespace core {

double Solver::analyze(FaultTree *ft, Solver::FTSolverType solver_type) {
    if (solver_type == FTSolverType::BottomUp) {
        return analyzeBottomUp(ft);
    } else if (solver_type == FTSolverType::BDD) {
        // TODO: POSSIBLE WAY TO SPEED UP COMPUTATION IS TO ADD ITE CACHE TABLE
        // TODO: AND MAKE SURE GENERATED HASH GOOD ENOUGH
        auto bdd_root = analyzeBDD(ft);
        double prob = 0;
        calc_prob(bdd_root, prob, 1);
        return prob;
    }

    std::cout << "Не установлен метод расчета!\n";
    return -1;
}

double Solver::analyzeBottomUp(FaultTree *ft) {
    Gate *root = ft->root();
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

    for (auto child: children) {
        double intermediate_prob;
        if (auto gate_ = dynamic_cast<Gate *>(child)) {
            intermediate_prob = analyzeBottomUpRecursive(gate_);
        } else if (auto basic_event = dynamic_cast<BasicEvent *>(child)) {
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

void Solver::calc_prob(BDDNode *node, double &overall_prob, double prev_prob) {
    if (node == &bdd_true)
        return;

    if (node == &bdd_false) {
        overall_prob += prev_prob;
        return;
    }
    auto basic_event = var_order[node->var - 1];
    double current_prob = basic_event->prob();
    calc_prob(node->high, overall_prob, prev_prob * current_prob);
    calc_prob(node->low, overall_prob, prev_prob * (1 - current_prob));
}

std::vector<std::vector<BasicEvent *>> Solver::findMinimalCutSets(FaultTree *ft) {
    std::vector<std::vector<BasicEvent *>> minimalCutSets;
    
    auto cutSets = find_cut_sets(ft);
    
    // sort cutSets by their size ascending to make intersection retrieval much easier
    for (int i = 0; i < cutSets.size(); i++)
        for (int j = i + 1; j < cutSets.size(); j++) {
            if (cutSets[i].size() > cutSets[j].size()) {
                auto temp = cutSets[i];
                cutSets[i] = cutSets[j];
                cutSets[j] = temp;
            }
        }
    
    // 0 - not mcs, 1 - mcs
    std::vector<int> mask(cutSets.size(), 0);
    for (int i = 0; i < cutSets.size(); i++) {
        // if we know that cut set is not mcs then there's no reason to consider it
        if (mask[i] == 1)
            continue;

        for (int j = i + 1; j < cutSets.size(); j++) {
            // if two different cut sets have same size => one cannot be subset of another
            if (cutSets[i].size() == cutSets[j].size())
                continue;
            auto compare_pointers = [](BasicEvent* p1, BasicEvent* p2) { return (p1 < p2); };
            std::sort(cutSets[i].begin(), cutSets[i].end(), compare_pointers);
            std::sort(cutSets[j].begin(), cutSets[j].end(), compare_pointers);
            std::vector<BasicEvent*> intersection;
            std::set_intersection(cutSets[i].begin(), cutSets[i].end(),
                                  cutSets[j].begin(), cutSets[j].end(),
                                  std::back_inserter(intersection));
            // if intersection size is equal to size of the smallest of two cut sets then the smallest is mcs and the another definitely is not mcs
            if (intersection.size() == cutSets[i].size())
                mask[j] = 1;
        }
    }
    for (int i = 0; i < mask.size(); i++)
        if (mask[i] == 0)
            minimalCutSets.push_back(cutSets[i]);

    return minimalCutSets;
}

std::vector<std::vector<BasicEvent*>> Solver::find_cut_sets(FaultTree* ft) {
    auto bdd_root = analyzeBDD(ft);
    std::vector<std::vector<BasicEvent*>> MCSs;
    std::vector<BasicEvent*> current;
    find_cut_sets(bdd_root, MCSs, current);
    return MCSs;
}

void Solver::find_cut_sets(BDDNode *node, std::vector<std::vector<BasicEvent*>>& all_mcs, std::vector<BasicEvent*>& current_mcs) {
    if (node == &bdd_true) {
        all_mcs.push_back(current_mcs);
        return;
    }

    if (node == &bdd_false)
        return;
    auto low_mcs(current_mcs);

    auto basic_event = var_order[node->var - 1];
    current_mcs.push_back(basic_event);

    find_cut_sets(node->high, all_mcs, current_mcs);
    find_cut_sets(node->low, all_mcs, low_mcs);
}

BDDNode *Solver::analyzeBDD(FaultTree *ft) {
    Gate *root = ft->root();

    return analyzeBDDRecursive(root);
}

BDDNode *Solver::analyzeBDDRecursive(Node *node) {
    if (auto basic_event = dynamic_cast<BasicEvent *>(node)) {
        auto found = std::find(var_order.begin(), var_order.end(), basic_event);
        if (found != var_order.end())// if basic event already presents in a tree
            return bdd_makenode(found - var_order.begin() + 1, &bdd_true, &bdd_false);

        var_order.push_back(basic_event);
        return bdd_makenode(var_order.size(), &bdd_true, &bdd_false);
    }

    auto gate = dynamic_cast<Gate *>(node);
    if (!gate) {
        std::cout << "неправильный тип\n";
        return nullptr;
    }

    auto children = gate->children();
    auto resulting_bdd = analyzeBDDRecursive(children[0]);

    for (auto child: children) {
        if (child == children[0])
            continue;

        auto bdd = analyzeBDDRecursive(child);
        if (gate->operator_() == Gate::Operator::AND)
            resulting_bdd = bdd_ite(resulting_bdd, bdd, &bdd_false);
        else if (gate->operator_() == Gate::Operator::OR)
            resulting_bdd = bdd_ite(resulting_bdd, &bdd_true, bdd);
        else {
            std::cout << "Неправильный оператор!\n";
            return nullptr;
        }
    }
    return resulting_bdd;
}

template<class T>
void Solver::hash_combine(size_t &seed, const T &v) {
    std::hash<T> hasher;
    seed ^= hasher(v) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
}

template<class T, class S, class A>
size_t Solver::hash(const T &val1, const S &val2, const A &val3) {
    size_t seed = 0;
    hash_combine(seed, val1);
    hash_combine(seed, val2);
    hash_combine(seed, val3);
    return seed;
}

BDDNode *Solver::bdd_makenode(std::size_t var, BDDNode *high, BDDNode *low) {
    size_t hash_ = hash(var, high, low);
    // no matching bucket found
    if (bdd_table.find(hash_) == bdd_table.end()) {
        bdd_table[hash_] = new BDDNode(var, high, low);
        return bdd_table[hash_];
    } else {
        BDDNode *node = bdd_table[hash_];// first node in bucket

        // search bucket for the matching node
        while (node->next && (node->var != var || node->high != high || node->low != low))
            node = node->next;

        // no matching node in bucket
        if (node->var != var || node->high != high || node->low != low) {
            // make new node and add to bucket
            auto newNode = new BDDNode(var, high, low);
            node->next = newNode;
            return newNode;
        } else {
            // found matching node in bucket
            return node;
        }
    }
}

BDDNode *Solver::bdd_restrict(BDDNode *subtree, std::size_t var, bool val) {
    if (subtree == &bdd_false || subtree == &bdd_true)
        return subtree;

    if (subtree->var > var)
        return subtree;

    if (subtree->var < var) {
        return bdd_makenode(subtree->var,
                            bdd_restrict(subtree->high, var, val),
                            bdd_restrict(subtree->low, var, val));
    }

    if (val)
        return bdd_restrict(subtree->high, var, val);
    return bdd_restrict(subtree->low, var, val);
}

BDDNode *Solver::bdd_ite(BDDNode *I, BDDNode *T, BDDNode *E) {
    // base cases
    if (I == &bdd_true)
        return T;
    if (I == &bdd_false)
        return E;
    if (T == E)
        return T;
    if (T == &bdd_true && E == &bdd_false)
        return I;

    // general cases
    // splitting variable must be the topmost root
    std::size_t split_var;
    if (I != &bdd_true && I != &bdd_false)
        split_var = I->var;
    if (T != &bdd_true && T != &bdd_false && split_var > T->var)
        split_var = T->var;
    if (E != &bdd_true && E != &bdd_false && split_var > E->var)
        split_var = E->var;

    BDDNode *Ixt = bdd_restrict(I, split_var, true);
    BDDNode *Txt = bdd_restrict(T, split_var, true);
    BDDNode *Ext = bdd_restrict(E, split_var, true);
    BDDNode *pos_ftor = bdd_ite(Ixt, Txt, Ext);

    BDDNode *Ixf = bdd_restrict(I, split_var, false);
    BDDNode *Txf = bdd_restrict(T, split_var, false);
    BDDNode *Exf = bdd_restrict(E, split_var, false);
    BDDNode *neg_ftor = bdd_ite(Ixf, Txf, Exf);

    BDDNode *result = bdd_makenode(split_var, pos_ftor, neg_ftor);
    return result;
}

ETSolver::ProbTable ETSolver::analyze(EventTree *et) {
    ProbTable table;
    auto init_event = et->initEvent();
    analyze(init_event->fork(), table);
    return table;
}

void ETSolver::analyze(FuncEvent *fork, ETSolver::ProbTable &table, double prev_prob) {
    auto paths = fork->paths();
    for (auto path: paths) {
        double prob = path->prob();

        if (path->faultTree()) {
            Solver solver;
            prob = solver.analyze(path->faultTree(), Solver::BDD);
            if (path->state() == Path::Failure)
                prob = 1 - prob;
        }

        if (path->sequence()) {
            table[path->sequence()->name()] = prev_prob * prob;
            continue;
        }

        analyze(path->fork(), table, prev_prob * prob);
    }
}

} // core