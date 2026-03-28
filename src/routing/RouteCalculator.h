#ifndef ROUTECALCULATOR_H
#define ROUTECALCULATOR_H

#include <vector>
#include "graph/Graph.h"

class RouteCalculator {
public:
    int calculateCost(const Graph& graph, const std::vector<int>& path);
};

#endif