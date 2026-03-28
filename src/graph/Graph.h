#ifndef GRAPH_H
#define GRAPH_H

#include <vector>

class Graph {
public:
    Graph(int vertices);
    void addEdge(int u, int v);
    void addEdge(int u, int v, int weight);
    int getVertices() const;
    const std::vector<std::vector<int>>& getAdjMatrix() const;
private:
    int V;
    std::vector<std::vector<int>> adjMatrix;
};

#endif