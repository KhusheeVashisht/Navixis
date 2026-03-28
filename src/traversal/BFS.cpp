#include "BFS.h"

std::vector<int> bfs(const Graph& graph, int start) {
    int V = graph.getVertices();
    std::vector<bool> visited(V, false);
    std::vector<int> result;
    std::queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        result.push_back(u);

        const auto& adj = graph.getAdjMatrix();
        for (int v = 0; v < V; ++v) {
            if (adj[u][v] != 0 && !visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }

    return result;
}