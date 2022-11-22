set(pugixml_src
        ../3rd-party/pugixml/pugiconfig.hpp
        ../3rd-party/pugixml/pugixml.cpp
        ../3rd-party/pugixml/pugixml.hpp)

add_library(pugixml_static STATIC ${pugixml_src})

set(core_src ../core/parser.cpp
        ../core/fault_tree.cpp
        ../core/analyze.cpp
        ../core/event.h
        ../core/solver.cpp
        ../core/event_tree.h)

add_library(core_static STATIC ${core_src})
target_link_libraries(core_static PUBLIC pugixml_static)

pybind11_add_module(example example.cpp)
target_link_libraries(example PUBLIC core_static)