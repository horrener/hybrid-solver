//
// Created by Artour on 07.05.2022.
//

#include "parser.h"
#include "fault_tree.h"
#include "event_tree.h"
#include "markov_chain.h"
#include "event.h"
#include "../3rd-party/pugixml/pugixml.hpp"

#include <string>
#include <unordered_map>
#include <functional>
#include <sstream>

namespace core {

FaultTree *Parser::toFaultTree(const pugi::xml_document& doc, std::string& error) {
    pugi::xml_node format = doc.child("opsa-mef");
    pugi::xml_node tree = format.first_child();
    if (std::string(tree.name()) != "define-fault-tree") {
        error = "Не является деревом отказов!";
        return nullptr;
    }

    pugi::xml_node root = tree.first_child();
    if (!root || std::string(root.name()) != "define-gate") {
        error = "Отсутствует корень дерева!";
        return nullptr;
    }
    std::string root_name = root.first_attribute().value();
    if (root_name.empty()) {
        error = "Атрибут имени не может быть пустым!";
        return nullptr;
    }

    std::unordered_map<std::string, Gate *> gates;
    std::unordered_map<std::string, BasicEvent *> basic_events;

    auto *ft = new FaultTree(tree.first_attribute().value());

    for (pugi::xml_node node = tree.first_child(); node; node = node.next_sibling()) {
        std::string node_type = node.name();
        if (node_type == "define-gate") {
            std::string gate_name = node.first_attribute().value();
            if (gate_name.empty()) {
                error = "Атрибут имени не может быть пустым!";
                return nullptr;
            }

            std::string gate_type = node.first_child().name();
            Gate::Operator op;
            if (gate_type == "or") {
                op = Gate::Operator::OR;
            } else if (gate_type == "and") {
                op = Gate::Operator::AND;
            } else {
                error = "Неопределенный тип оператора промежуточного события!";
                return nullptr;
            }
            gates[gate_name] = new Gate(op, gate_name);
        } else if (node_type == "define-basic-event") {
            std::string event_name = node.first_attribute().value();
            if (event_name.empty()) {
                error = "Атрибут имени не может быть пустым!";
                return nullptr;
            }

            std::string probability_string = node.first_child().first_attribute().value();
            if (probability_string.empty()) {
                error = "Значение вероятности не может быть пустым!";
                return nullptr;
            }

            double probability = std::stod(probability_string);
            if (probability < 0 || probability > 1) {
                error = "Вероятность должна быть в промежутке от 0 до 1";
                return nullptr;
            }
            basic_events[event_name] = new BasicEvent(probability, event_name);
        }
    }

    pugi::xml_node model_data = tree.next_sibling();
    if (model_data && std::string(model_data.name()) == "model-data") {
        for (pugi::xml_node node = model_data.first_child(); node; node = node.next_sibling()) {
            std::string node_type = node.name();
            if (node_type == "define-basic-event") {
                std::string event_name = node.first_attribute().value();
                if (event_name.empty()) {
                    error = "Атрибут имени не может быть пустым!";
                    return nullptr;
                }

                std::string probability_string = node.first_child().first_attribute().value();
                if (probability_string.empty()) {
                    error = "Значение вероятности не может быть пустым!";
                    return nullptr;
                }

                double probability = std::stod(probability_string);
                if (probability < 0 || probability > 1) {
                    error = "Вероятность должна быть в промежутке от 0 до 1";
                    return nullptr;
                }
                basic_events[event_name] = new BasicEvent(probability, event_name);
            }
        }
    }

    ft->setRoot(gates[root_name]);

    for (pugi::xml_node node = tree.first_child(); node; node = node.next_sibling()) {
        std::string node_type = node.name();
        if (node_type == "define-gate") {
            std::string gate_name = node.first_attribute().value();
            for (pugi::xml_node child = node.first_child().first_child(); child; child = child.next_sibling()) {
                std::string child_name = child.first_attribute().value();
                if (child_name.empty()) {
                    error = "Атрибут имени не может быть пустым!";
                    return nullptr;
                }

                auto found = gates.find(child_name);
                Node *end = nullptr;
                if (found == gates.end()) {
                    auto found_ = basic_events.find(child_name);
                    end = basic_events[child_name];
                } else
                    end = gates[child_name];

                FaultTree::connectNodes(gates[gate_name], end);
            }
        }
    }
    return ft;
}

EventTree *Parser::toEventTree(const pugi::xml_document& doc, std::string& error) {
    pugi::xml_node format = doc.child("opsa-mef");

    pugi::xml_node init_event_xml = format.first_child();
    if (std::string(init_event_xml.name()) != "define-initiating-event") {
        error = "Отсутствует инициализирующее событие!";
        return nullptr;
    }
    auto init_event = new InitEvent(init_event_xml.first_attribute().value());

    pugi::xml_node tree = init_event_xml.next_sibling();
    if (std::string(tree.name()) != "define-event-tree") {
        error = "Не является деревом событий!";
        return nullptr;
    }

    auto event_tree = new EventTree(std::string(tree.first_attribute().value()), init_event);
    std::unordered_map<std::string, FuncEvent *> func_events;
    std::unordered_map<std::string, Sequence *> sequences;

    std::function<bool(FuncEvent *, pugi::xml_node)> parse_fork_recursively;
    parse_fork_recursively = [&error, &func_events, &parse_fork_recursively, &sequences](FuncEvent *fork, pugi::xml_node fork_node) {
        for (auto path_node = fork_node.first_child(); path_node; path_node = path_node.next_sibling()) {
            std::string state_str = path_node.first_attribute().value();
            Path::State state;
            if (state_str == "success")
                state = Path::Success;
            else if (state_str == "failure")
                state = Path::Failure;
            else {
                error = "Некорректное состояние!";
                return false;
            }

            Path *path = nullptr;

            auto path_first_child = path_node.first_child();
            std::string path_first_child_name = path_first_child.name();
            if (path_first_child_name == "include") {
                auto path_to_ft = std::string(path_first_child.attribute("fault-tree").value());
                auto ft = Parser::openFaultTree(path_to_ft.c_str(), error);
                if (!ft) {
                    error = "Во время парсинга ссылочного дерева произошла ошибка: " + error;
                    return false;
                }

                path = new Path(state, ft);
                path->setFaultTreeSavePath(path_to_ft);
            } else if (path_first_child_name == "collect-expression") {
                std::string prob_str = path_first_child.first_child().first_attribute().value();
                if (prob_str.empty()) {
                    error = "Значение вероятности не может быть пустым!";
                    return false;
                }

                double path_prob = std::stod(prob_str);
                if (path_prob < 0 || path_prob > 1) {
                    error = "Вероятность должна быть в промежутке от 0 до 1";
                    return false;
                }

                path = new Path(state, path_prob);
            } else {
                error = "Некорректный тип пути!";
                return false;
            }

            fork->addPath(path);

            auto child_node = path_node.first_child().next_sibling();
            if (child_node.empty()) {
                continue;
            }

            std::string child_node_type = child_node.name();
            std::string child_node_name = child_node.first_attribute().value();
            if (child_node_name.empty()) {
                error = "Атрибут имени не может быть пустым!";
                return false;
            }

            if (child_node_type == "fork") {
                auto child_fork = func_events[child_node_name];
                path->setFork(child_fork);
                if (!parse_fork_recursively(child_fork, child_node))
                    return false;
            } else if (child_node_type == "sequence") {
                auto sequence = sequences[child_node_name];
                path->setSequence(sequence);
                continue;
            } else {
                error = "Тип не является ни функциональным событием, ни конечным событием!";
                return false;
            }
        }
        return true;
    };

    for (auto node = tree.first_child(); node; node = node.next_sibling()) {
        std::string node_type = node.name();
        if (node_type == "define-functional-event") {
            std::string name = node.first_attribute().value();
            if (name.empty()) {
                error = "Атрибут имени не может быть пустым!";
                return nullptr;
            }

            auto func_event = new FuncEvent(name);
            func_events[name] = func_event;
        } else if (node_type == "define-sequence") {
            std::string name = node.first_attribute().value();
            if (name.empty()) {
                error = "Атрибут имени не может быть пустым!";
                return nullptr;
            }

            auto sequence = new Sequence(name);
            sequences[name] = sequence;
        } else if (node_type == "initial-state") {
            auto fork_node = node.first_child();
            std::string func_event_name = fork_node.first_attribute().value();
            if (func_event_name.empty()) {
                error = "Атрибут имени не может быть пустым!";
                return nullptr;
            }

            auto fork = func_events[func_event_name];
            init_event->setFork(fork);
            if (!parse_fork_recursively(fork, fork_node))
                return nullptr;
        } else {
            error = "Некорректный тип вершины дерева!";
            return nullptr;
        }
    }

    return event_tree;
}

MarkovChain *Parser::toMarkovChain(const pugi::xml_document& doc, std::string& error) {
    pugi::xml_node format = doc.child("opsa-mef");
    pugi::xml_node tree = format.first_child();

    MarkovChain* mc = nullptr;
    std::string _name;
    std::string _type;
    std::string _from;
    std::string _to;
    std::string _prob_string;
    std::string _link = "";
    double _prob = 1.0;

    std::string tree_name = tree.name();
    if (tree_name == "define-markov-chain") {
        mc = new MarkovChain(tree.first_attribute().value());
    }
    else
        std::cout << "Error";

    for (pugi::xml_node node = tree.first_child(); node; node = node.next_sibling()) {

        std::string nodeType = node.name();
        if (nodeType == "define-state") {
            _name = node.first_attribute().value();
            _type = node.first_attribute().next_attribute().value();
            mc->add_state(_name, _type);
        }
        else if (nodeType == "define-edge"){
            _from = node.first_attribute().value();
            _to = node.first_attribute().next_attribute().value();

            std::string node_first_child_name = node.first_child().name();
            if (node_first_child_name == "double") {
                _prob_string = node.first_child().first_attribute().value();
                _prob = std::stod(_prob_string);
            }
            else if (node_first_child_name == "include"){
                _link = node.first_child().first_attribute().value();
                std::string node_next_sibl_name = node.first_child().name();
                if(node_next_sibl_name == "double"){
                    _prob_string = node.first_child().next_sibling().first_attribute().value();
                    _prob = std::stod(_prob_string);
                }
                else
                    _prob = 1;
            }

            mc->add_edge(_from, _to, _prob, _link);
        }
    }

    return mc;
}
std::pair<FaultTree *, EventTree *> Parser::openFile(const char* file_name, std::string& error) {
    pugi::xml_document doc;
    pugi::xml_parse_result result = doc.load_file(file_name);

    if (!result) {
        error = "Файл не содержит ни дерево отказов, ни дерево событий!";
        return std::make_pair(nullptr, nullptr);
    }

    auto et = Parser::toEventTree(doc, error);
    if (!et && error != "Отсутствует инициализирующее событие!")
        return std::make_pair(nullptr, nullptr);

    auto ft = Parser::toFaultTree(doc, error);
    if (!ft && error != "Не является деревом отказов!")
        return std::make_pair(nullptr, nullptr);

    error = "Файл не содержит ни дерево отказов, ни дерево событий!";
    return std::make_pair(ft, et);
}

FaultTree *Parser::openFaultTree(const char *file_name, std::string& error) {
    pugi::xml_document doc;
    pugi::xml_parse_result result = doc.load_file(file_name);

    if (!result) {
        error = result.description();
        return nullptr;
    }

    auto ft = Parser::toFaultTree(doc, error);
    return ft;
}

EventTree *Parser::openEventTree(const char *file_name, std::string& error) {
    pugi::xml_document doc;
    pugi::xml_parse_result result = doc.load_file(file_name);

    if (!result) {
        error = result.description();
        return nullptr;
    }

    auto et = Parser::toEventTree(doc, error);
    return et;
}

MarkovChain *Parser::openMarkovChain(const char *file_name, std::string& error) {
    pugi::xml_document doc;
    pugi::xml_parse_result result = doc.load_file(file_name);

    if (!result) {
        error = result.description();
        return nullptr;
    }

    auto mc = Parser::toMarkovChain(doc, error);
    return mc;
}

void XMLWriter::write(FaultTree *fault_tree, const char* file_path) {
    pugi::xml_document doc;
    auto declarationNode = doc.append_child(pugi::node_declaration);
    declarationNode.append_attribute("version")    = "1.0";

    auto opsaMefNode = doc.append_child("opsa-mef");
    auto faultTreeNode = opsaMefNode.append_child("define-fault-tree");
    faultTreeNode.append_attribute("name") = fault_tree->name().c_str();

    auto root = fault_tree->root();

    std::unordered_map<Gate*, bool> visited_gates;
    std::function<void(Gate*)> addGates;
    addGates = [&visited_gates, &faultTreeNode, &addGates](Gate* gate) {
        if (visited_gates.find(gate) != visited_gates.end())
            return;
        visited_gates[gate] = true;

        auto gateNode = faultTreeNode.append_child("define-gate");
        gateNode.append_attribute("name") = gate->name().c_str();

        std::string operator_str;
        if (gate->operator_() == Gate::AND)
            operator_str = "and";
        else if (gate->operator_() == Gate::OR)
            operator_str = "or";
        auto operatorNode = gateNode.append_child(operator_str.c_str());

        auto children = gate->children();
        for (auto child: gate->children()) {
            std::string type_str;
            if (child->type() == Node::Gate)
                type_str = "gate";
            else if (child->type() == Node::BasicEvent)
                type_str = "basic-event";
            auto childNode = operatorNode.append_child(type_str.c_str());
            childNode.append_attribute("name") = child->name().c_str();
        }

        for (auto child : gate->children())
            if (auto gate_ = dynamic_cast<Gate*>(child))
                addGates(gate_);
    };

    std::unordered_map<BasicEvent*, bool> visited_basic_events;
    std::function<void(Gate*)> addBasicEvents;
    addBasicEvents = [&visited_basic_events, &faultTreeNode, &addBasicEvents](Gate* gate) {
        auto children = gate->children();
        for (auto child: children) {
            if (auto basic_event = dynamic_cast<BasicEvent*>(child)) {
                if (visited_basic_events.find(basic_event) != visited_basic_events.end())
                    continue;

                auto defineBasicEventNode = faultTreeNode.append_child("define-basic-event");
                defineBasicEventNode.append_attribute("name") = basic_event->name().c_str();

                std::ostringstream streamObj;
                streamObj << basic_event->prob();
                auto floatNode = defineBasicEventNode.append_child("float");
                floatNode.append_attribute("value") = streamObj.str().c_str();

                visited_basic_events[basic_event] = true;
            } else if (auto gate_ = dynamic_cast<Gate*>(child))
                addBasicEvents(gate_);
        }
    };

    addGates(root);
    addBasicEvents(root);

    doc.save_file(file_path);
}

void XMLWriter::write(EventTree *event_tree, const char *file_path) {
    pugi::xml_document doc;
    auto declarationNode = doc.append_child(pugi::node_declaration);
    declarationNode.append_attribute("version")    = "1.0";

    auto opsaMefNode = doc.append_child("opsa-mef");

    auto init_event = event_tree->initEvent();
    auto initEventNode = opsaMefNode.append_child("define-initiating-event");
    initEventNode.append_attribute("name") = init_event->name().c_str();

    auto eventTreeNode = opsaMefNode.append_child("define-event-tree");
    eventTreeNode.append_attribute("name") = event_tree->name().c_str();

    std::function<void(FuncEvent*)> addFuncEvents;
    addFuncEvents = [&addFuncEvents, &eventTreeNode] (FuncEvent* event) {
        auto funcEventNode = eventTreeNode.append_child("define-functional-event");
        funcEventNode.append_attribute("name") = event->name().c_str();

        auto paths = event->paths();
        for (auto path : paths)
            if (path->fork())
                addFuncEvents(path->fork());
    };

    std::function<void(FuncEvent*)> addSequences;
    addSequences = [&addSequences, &eventTreeNode] (FuncEvent* event) {
        auto paths = event->paths();
        for (auto path : paths) {
            if (path->sequence()) {
                auto sequenceNode = eventTreeNode.append_child("define-sequence");
                sequenceNode.append_attribute("name") = path->sequence()->name().c_str();
            }

            if (path->fork())
                addSequences(path->fork());
        }
    };

    addFuncEvents(init_event->fork());
    addSequences(init_event->fork());

    auto initStateNode = eventTreeNode.append_child("initial-state");

    std::function<void(FuncEvent*, pugi::xml_node&)> addForks;
    addForks = [&addForks] (FuncEvent* event, pugi::xml_node& node) {
        auto forkNode = node.append_child("fork");
        forkNode.append_attribute("functional-event") = event->name().c_str();

        for (auto path: event->paths()) {
            auto pathNode = forkNode.append_child("path");
            std::string state_str;
            if (path->state() == Path::Failure)
                state_str = "failure";
            else if (path->state() == Path::Success)
                state_str = "success";
            pathNode.append_attribute("state") = state_str.c_str();

            if (path->prob() != -1) {
                std::ostringstream streamObj;
                streamObj << path->prob();

                auto floatNode = pathNode.append_child("collect-expression").append_child("float");
                floatNode.append_attribute("value") = streamObj.str().c_str();
            } else if (path->faultTree()) {
                auto includeNode = pathNode.append_child("include");
                includeNode.append_attribute("fault-tree") = path->faultTreeSavePath().c_str();
            }

            if (path->sequence()) {
                auto sequenceNode = pathNode.append_child("sequence");
                sequenceNode.append_attribute("name") = path->sequence()->name().c_str();
            } else if (path->fork())
                addForks(path->fork(), pathNode);
        }
    };

    addForks(init_event->fork(), initStateNode);

    doc.save_file(file_path);
}

} // core