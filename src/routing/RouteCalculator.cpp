#include "RouteCalculator.h"

int RouteCalculator::calculateCost(const Graph& graph, const std::vector<int>& path) {
    int cost = 0;
    const auto& adj = graph.getAdjMatrix();
    for (size_t i = 0; i < path.size() - 1; ++i) {
        cost += adj[path[i]][path[i+1]];
    }
    return cost;
}