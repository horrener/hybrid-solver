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

set(src core/main.cpp
        core/parser.h
        core/parser.cpp
        core/fault_tree.cpp
        core/fault_tree.h
        core/event.h
        core/solver.cpp
        core/solver.h
        core/event_tree.h)

add_executable(${PROJECT_NAME} ${src} ${third-party})