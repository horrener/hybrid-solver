//
// Created by Artour on 07.05.2022.
//

#ifndef HYBRID_SOLVER_PARSER_H
#define HYBRID_SOLVER_PARSER_H

#include <iostream>

namespace pugi {
class xml_document;
}

namespace core {

class FaultTree;
class EventTree;

class Parser {
public:
    static std::pair<FaultTree*, EventTree*> openFile(const char* file_name);
    static FaultTree* openFaultTree(const char* file_name);
    static EventTree* openEventTree(const char* file_name);

private:
    static FaultTree *toFaultTree(const pugi::xml_document& doc);
    static EventTree *toEventTree(const pugi::xml_document& doc);
};


class XMLWriter {
public:
    static void write(FaultTree* fault_tree, const char* file_path);
    static void write(EventTree* event_tree, const char* file_path);
};

} // core

#endif //HYBRID_SOLVER_PARSER_H
