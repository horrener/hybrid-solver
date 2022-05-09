//
// Created by Artour on 07.05.2022.
//

#ifndef HYBRID_SOLVER_PARSER_H
#define HYBRID_SOLVER_PARSER_H

class FaultTree;

class Parser {
public:
    static FaultTree* to_ft(const char* file_name);
};


#endif //HYBRID_SOLVER_PARSER_H
