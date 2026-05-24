#pragma once

#include "GraphList.hpp"
#include "GraphMatrix.hpp"

#include <vector>

struct GeneratedEdge {
    int from;
    int to;
    int weight;
};

std::vector<GeneratedEdge> generateRandomEdges(
    int vertices,
    double density,
    int minWeight = 1,
    int maxWeight = 100
);

GraphList buildListGraph(int vertices, const std::vector<GeneratedEdge>& edges);
GraphMatrix buildMatrixGraph(int vertices, const std::vector<GeneratedEdge>& edges);