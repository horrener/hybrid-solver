find_package(Qt6 COMPONENTS Widgets Core REQUIRED)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(gui main.cpp
        mainwindow.cpp
        event.cpp
        graphics_view.cpp
        fault_tree.cpp
        scene.cpp
        dialogs.cpp
        event_tree.cpp
        computewindow.cpp
        icons/resources.qrc)

set(APP_ICON ${CMAKE_CURRENT_SOURCE_DIR}/icons/appicon.rc)

add_executable(${PROJECT_NAME}-gui WIN32 ${APP_ICON} ${gui})

# https://github.com/rajeevdev/KDStateMachineEditorEx/blob/29decec6b2f1acfe4c335fe2b0ef16185b512d35/cmake/FindGraphviz.cmake
find_package(Graphviz REQUIRED)
include_directories(${_GRAPHVIZ_INCLUDE_DIR})

add_library(json SHARED ../3rd-party/nlohmann/json.hpp)

target_link_libraries(${PROJECT_NAME}-gui
        PRIVATE Qt6::Widgets Qt6::Core
        PRIVATE ${_GRAPHVIZ_LIBRARY_DIR}/cgraph.lib ${_GRAPHVIZ_LIBRARY_DIR}/gvc.lib
        PRIVATE core
        PRIVATE json)