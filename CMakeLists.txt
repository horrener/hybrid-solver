cmake_minimum_required(VERSION 3.10)

project(hybrid-solver
        LANGUAGES CXX
        VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(pugixml_src
        3rd-party/pugixml/pugiconfig.hpp
        3rd-party/pugixml/pugixml.cpp
        3rd-party/pugixml/pugixml.hpp)

add_library(pugixml SHARED ${pugixml_src})

set(core_src core/parser.cpp
        core/fault_tree.cpp
        core/event.h
        core/solver.cpp
        core/event_tree.h)

add_library(core SHARED ${core_src})
target_link_libraries(core PUBLIC pugixml)

set(Boost_DEBUG ON)
set(Boost_ARCHITECTURE "-x64")
# set(Boost_USE_STATIC_LIBS ON)
find_package(Boost COMPONENTS program_options REQUIRED)
include_directories(${Boost_INCLUDE_DIR})

add_executable(${PROJECT_NAME} core/hybrid-solver.cpp)
target_link_libraries(${PROJECT_NAME} PUBLIC core
        PUBLIC ${Boost_LIBRARIES})
message(${Boost_LIBRARIES})

find_package(Qt6 COMPONENTS Widgets Core REQUIRED)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(gui gui/main.cpp
        gui/mainwindow.cpp
        gui/event.cpp
        gui/graphics_view.cpp
        gui/fault_tree.cpp
        gui/scene.cpp
        gui/dialogs.cpp
        gui/event_tree.cpp
        gui/computewindow.cpp
        gui/icons/resources.qrc)

set(APP_ICON ${CMAKE_CURRENT_SOURCE_DIR}/gui/icons/appicon.rc)

add_executable(${PROJECT_NAME}-gui WIN32 ${APP_ICON} ${gui})

set(CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake/ ${CMAKE_MODULE_PATH})

# https://github.com/rajeevdev/KDStateMachineEditorEx/blob/29decec6b2f1acfe4c335fe2b0ef16185b512d35/cmake/FindGraphviz.cmake
find_package(Graphviz REQUIRED)
include_directories(${_GRAPHVIZ_INCLUDE_DIR})

add_library(json SHARED 3rd-party/nlohmann/json.hpp)

target_link_libraries(${PROJECT_NAME}-gui
        PUBLIC Qt6::Widgets Qt6::Core
        PUBLIC ${_GRAPHVIZ_LIBRARY_DIR}/cgraph.lib ${_GRAPHVIZ_LIBRARY_DIR}/gvc.lib
        PUBLIC core
        PUBLIC json)

