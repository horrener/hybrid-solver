//
// Created by Artour on 09.05.2022.
//

#ifndef HYBRID_SOLVER__SOLVER_H
#define HYBRID_SOLVER__SOLVER_H

class FaultTree;
class Gate;

class Solver {
public:
    enum FTSolverType {
        BottomUp,
        BDD
    };

    double analyze(FaultTree*, FTSolverType);

private:
    static double analyzeBottomUp(FaultTree*);
    static double analyzeBottomUpRecursive(Gate*);
};


#endif//HYBRID_SOLVER__SOLVER_H
