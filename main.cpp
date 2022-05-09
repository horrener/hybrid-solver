//
// Created by Artour on 07.05.2022.
//

#include <iostream>

#include "parser.h"
#include "fault_tree.h"

int main() {
    Parser::to_ft("../ThreeOrOneAndAndBasicEvent.xml");
    return 0;
}