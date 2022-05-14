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
        core/parser.cpp
        core/fault_tree.cpp
        core/event.h
        core/solver.cpp
        core/event_tree.h)

add_executable(${PROJECT_NAME} ${src} ${third-party})

find_package(Qt5 COMPONENTS Widgets Core REQUIRED)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(gui gui/main.cpp
        gui/mainwindow.cpp)

add_executable(${PROJECT_NAME}-gui ${gui})

target_link_libraries(${PROJECT_NAME}-gui Qt5::Widgets Qt5::Core)