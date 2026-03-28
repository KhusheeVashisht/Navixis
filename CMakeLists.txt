cmake_minimum_required(VERSION 3.16)
project(Navixis)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

include_directories(src)

add_executable(Navixis
    src/main.cpp
    src/graph/Graph.cpp
    src/traversal/BFS.cpp
    src/traversal/DFS.cpp
    src/cache/LRUCache.cpp
    src/routing/RouteCalculator.cpp
    src/gui/MainWindow.cpp
)

target_link_libraries(Navixis Qt6::Core Qt6::Widgets)