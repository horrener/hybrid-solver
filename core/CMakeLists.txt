set(pugixml_src
        ../3rd-party/pugixml/pugiconfig.hpp
        ../3rd-party/pugixml/pugixml.cpp
        ../3rd-party/pugixml/pugixml.hpp)

add_library(pugixml SHARED ${pugixml_src})

set(core_src parser.cpp
        fault_tree.cpp
        analyze.cpp
        event.h
        solver.cpp
        event_tree.h
        markov_chain.h)

add_library(core SHARED ${core_src})
include_directories(core PRIVATE "${CMAKE_SOURCE_DIR}/3rd-party/eigen")
target_link_libraries(core PUBLIC pugixml)

set(Boost_DEBUG ON)
set(Boost_ARCHITECTURE "-x64")
set(Boost_USE_STATIC_LIBS OFF)
set(Boost_USE_STATIC_RUNTIME OFF)
set(Boost_USE_MULTITHREADED ON)

find_package(Boost COMPONENTS program_options REQUIRED)

add_executable(${PROJECT_NAME} hybrid-solver.cpp)
target_include_directories(${PROJECT_NAME} PRIVATE ${Boost_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME} PRIVATE core
        PRIVATE Boost::program_options)