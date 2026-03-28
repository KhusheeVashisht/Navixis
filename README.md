# Navixis - Smart Campus Navigation System

A modular C++ application for smart campus navigation using graph algorithms.

## Features

- Graph representation using adjacency matrix
- BFS and DFS traversal algorithms
- LRU Cache for efficient data management
- Route cost calculation
- Qt-based GUI

## Building

This project uses CMake and requires Qt6.

### Prerequisites

- CMake 3.16 or higher
- Qt6 (with MinGW support on Windows)
- MinGW compiler

### Build Steps

1. Clone or navigate to the project directory.
2. Create a build directory: `mkdir build && cd build`
3. Configure with CMake: `cmake .. -G "MinGW Makefiles"`
4. Build: `mingw32-make`

## Usage

Run the executable `Navixis` to launch the GUI application.

## Project Structure

```
Navixis/
├── CMakeLists.txt
├── src/
│   ├── main.cpp
│   ├── graph/
│   │   ├── Graph.h
│   │   └── Graph.cpp
│   ├── traversal/
│   │   ├── BFS.h
│   │   ├── BFS.cpp
│   │   ├── DFS.h
│   │   └── DFS.cpp
│   ├── cache/
│   │   ├── LRUCache.h
│   │   └── LRUCache.cpp
│   ├── routing/
│   │   ├── RouteCalculator.h
│   │   └── RouteCalculator.cpp
│   └── gui/
│       ├── MainWindow.h
│       └── MainWindow.cpp
├── .github/
│   └── copilot-instructions.md
└── README.md
```