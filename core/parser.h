//
// Created by Artour on 07.05.2022.
//

#ifndef HYBRID_SOLVER_PARSER_H
#define HYBRID_SOLVER_PARSER_H

namespace core {

class FaultTree;
class EventTree;

class Parser {
public:
    static FaultTree *toFaultTree(const char *file_name);

    static EventTree *toEventTree(const char *file_name);
};

} // core

#endif //HYBRID_SOLVER_PARSER_H
