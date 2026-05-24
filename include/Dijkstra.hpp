#pragma once

#include "GraphList.hpp"
#include "GraphMatrix.hpp"

#include <vector>

const int INF = 1000000000;

struct DijkstraResult {
    std::vector<int> distance;
    std::vector<int> previous;
};

DijkstraResult dijkstra(const GraphList& graph, int start);
DijkstraResult dijkstra(const GraphMatrix& graph, int start);
std::vector<int> buildPath(const DijkstraResult& result, int target);