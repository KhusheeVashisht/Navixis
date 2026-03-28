#include "DFS.h"

void dfsUtil(const Graph& graph, int u, std::vector<bool>& visited, std::vector<int>& result) {
    visited[u] = true;
    result.push_back(u);

    const auto& adj = graph.getAdjMatrix();
    int V = graph.getVertices();
    for (int v = 0; v < V; ++v) {
        if (adj[u][v] != 0 && !visited[v]) {
            dfsUtil(graph, v, visited, result);
        }
    }
}

std::vector<int> dfs(const Graph& graph, int start) {
    int V = graph.getVertices();
    std::vector<bool> visited(V, false);
    std::vector<int> result;
    dfsUtil(graph, start, visited, result);
    return result;
}