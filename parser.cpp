//
// Created by Artour on 07.05.2022.
//

#include "parser.h"
#include "fault_tree.h"
#include "event.h"
#include "3rd-party/pugixml/pugixml.hpp"

#include <string>
#include <unordered_map>

FaultTree *Parser::to_ft(const char *file_name) {
    pugi::xml_document doc;
    pugi::xml_parse_result result = doc.load_file(file_name);

    if (!result) {
        std::cout << "XML [" << file_name << "] parsed with errors\n";
        std::cout << "Error description: " << result.description() << "\n";
        return nullptr;
    }

    pugi::xml_node format = doc.child("opsa-mef");
    pugi::xml_node tree = format.first_child();
    if (std::string(tree.name()) != "define-fault-tree") {
        std::cout << "не fault tree";
        return nullptr;
    }

    pugi::xml_node root = tree.first_child();
    if (!root or std::string(root.name()) != "define-gate") {
        std::cout << "Нет корня\n";
        return nullptr;
    }
    std::string root_name = root.first_attribute().value();

    std::unordered_map<std::string, Gate*> gates;
    std::unordered_map<std::string, BasicEvent*> basic_events;

    auto* ft = new FaultTree(tree.first_attribute().value());

    for (pugi::xml_node node = tree.first_child(); node; node = node.next_sibling()) {
        std::string node_type = node.name();
        if (node_type == "define-gate") {
            std::string gate_name = node.first_attribute().value();
            std::string gate_type = node.first_child().name();
            Gate::Operator op;
            if (gate_type == "or") {
                op = Gate::Operator::OR;
            }
            else if (gate_type == "and") {
                op = Gate::Operator::AND;
            }
            else {
                std::cout << "undefined gate type\n";
                return nullptr;
            }
            gates[gate_name] = new Gate(op);
        }
        else if (node_type == "define-basic-event") {
            std::string event_name = node.first_attribute().value();
            std::string probability_string = node.first_child().first_attribute().value();
            double probability = std::stod(probability_string);
            basic_events[event_name] = new BasicEvent(probability);
        }
    }

    pugi::xml_node model_data = tree.next_sibling();
    if (model_data and std::string(model_data.name()) == "model-data") {
        for (pugi::xml_node node = model_data.first_child(); node; node = node.next_sibling()) {
            std::string node_type = node.name();
            if (node_type == "define-basic-event") {
                std::string event_name = node.first_attribute().value();
                std::string probability_string = node.first_child().first_attribute().value();
                double probability = std::stod(probability_string);
                basic_events[event_name] = new BasicEvent(probability);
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
                auto found = gates.find(child_name);
                Node* end = nullptr;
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
