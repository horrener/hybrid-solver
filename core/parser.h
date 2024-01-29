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
class MarkovChain;

class Parser {
public:
    static std::pair<FaultTree*, EventTree*> openFile(const char* file_name, std::string& error);
    static FaultTree* openFaultTree(const char* file_name, std::string& error);
    static EventTree* openEventTree(const char* file_name, std::string& error);
    static MarkovChain* openMarkovChain(const char* file_name, std::string& error);

private:
    static FaultTree *toFaultTree(const pugi::xml_document& doc, std::string& error);
    static EventTree *toEventTree(const pugi::xml_document& doc, std::string& error);
    static MarkovChain *toMarkovChain(const pugi::xml_document& doc, std::string& error);
};


class XMLWriter {
public:
    static void write(FaultTree* fault_tree, const char* file_path);
    static void write(EventTree* event_tree, const char* file_path);
};

} // core

#endif //HYBRID_SOLVER_PARSER_H
