cmake_minimum_required(VERSION 3.19)

project(hybrid-solver
        LANGUAGES CXX
        VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake/ ${CMAKE_MODULE_PATH})

add_subdirectory(3rd-party)

if (C_EXTENSION)
    add_subdirectory(python)
    return()
endif()

set (CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set (CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_subdirectory(gui)
add_subdirectory(core)

install(TARGETS ${PROJECT_NAME}
        RUNTIME
        DESTINATION bin
        COMPONENT core)

install(TARGETS ${PROJECT_NAME}-gui
        RUNTIME
        DESTINATION bin
        COMPONENT gui)

include(GetPrerequisites)
get_prerequisites(${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${PROJECT_NAME}-gui.exe DEPENDENCIES 0 0 "" "")

foreach(DEPENDENCY_FILE ${DEPENDENCIES})
    gp_resolve_item("${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${PROJECT_NAME}-gui.exe" "${DEPENDENCY_FILE}" "" "" resolved_file)
    list(APPEND _output ${resolved_file})
endforeach()

install(FILES ${_output}
        DESTINATION bin
        COMPONENT gui)
set(CPACK_COMPONENTS_ALL core gui)

include(CPack)
