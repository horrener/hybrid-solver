cmake_minimum_required(VERSION 3.10)

project(hybrid-solver
        LANGUAGES CXX
        VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(third-party
        3rd-party/pugixml/pugiconfig.hpp
        3rd-party/pugixml/pugixml.cpp
        3rd-party/pugixml/pugixml.hpp)

set(src main.cpp parser.h parser.cpp fault_tree.cpp fault_tree.h event.cpp event.h solver.cpp solver.h
        event_tree.cpp event_tree.h)

add_executable(${PROJECT_NAME} ${src} ${third-party})