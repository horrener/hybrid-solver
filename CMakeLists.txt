cmake_minimum_required(VERSION 3.14)

project(hybrid-solver
        LANGUAGES CXX
        VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

add_subdirectory(3rd-party)

if (C_EXTENSION)
    add_subdirectory(python)
    return()
endif()

# set (CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
# set (CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

if (NOT CORE_ONLY)
    add_subdirectory(gui)
endif()
add_subdirectory(core)

# install(TARGETS ${PROJECT_NAME}
#         RUNTIME
#         DESTINATION bin
#         COMPONENT core)

# set(CPACK_COMPONENTS_ALL core gui)

# include(CPack)
