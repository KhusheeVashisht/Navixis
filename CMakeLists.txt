cmake_minimum_required(VERSION 3.16)
project(Navixis LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt 6 dependency (no version pinning, allow Qt 6.11.0 and forward)
find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

add_executable(Navixis
    src/main.cpp
    src/graph/Graph.cpp
    src/traversal/BFS.cpp
    src/traversal/DFS.cpp
    src/cache/LRUCache.cpp
    src/routing/RouteCalculator.cpp
    src/gui/MainWindow.cpp
    src/gui/CityMapWidget.cpp
)

target_include_directories(Navixis PRIVATE src)

# Link Qt 6 modules correctly
target_link_libraries(Navixis PRIVATE Qt6::Core Qt6::Widgets)