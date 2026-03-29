# Minimum CMake version required for Qt6 support
cmake_minimum_required(VERSION 3.16)

# Project definition with C++ language specification
project(Navixis LANGUAGES CXX)

# Set C++ standard to 17 (required for Qt6)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt6 (compatible with 6.11.0) with required components
find_package(Qt6 6.11 REQUIRED COMPONENTS Core Widgets)

# Enable Qt6 automatic features
set(CMAKE_AUTOMOC ON)  # Automatic MOC (Meta-Object Compiler) for signals/slots
set(CMAKE_AUTORCC ON)  # Automatic RCC (Resource Compiler) for resources
set(CMAKE_AUTOUIC ON)  # Automatic UIC (User Interface Compiler) for .ui files

# Define executable with all source files
add_executable(Navixis
    src/main.cpp
    src/graph/Graph.cpp
    src/traversal/BFS.cpp
    src/traversal/DFS.cpp
    src/cache/LRUCache.cpp
    src/routing/RouteCalculator.cpp
    src/gui/MainWindow.cpp
    src/gui/CityMapWidget.cpp
    src/gui/NodeItem.cpp  # New clickable node class
)

# Include source directory for headers
target_include_directories(Navixis PRIVATE src)

# Link Qt6 libraries (Core and Widgets for GUI application)
target_link_libraries(Navixis PRIVATE Qt6::Core Qt6::Widgets)