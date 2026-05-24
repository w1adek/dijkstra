#pragma once

#include "Edge.hpp"

#include <vector>

class GraphList {
private:
    int vertices;
    std::vector<std::vector<Edge>> adjacencyList;

public:
    explicit GraphList(int vertices);

    void addEdge(int from, int to, int weight);
    int getVertices() const;
    const std::vector<Edge>& getNeighbors(int vertex) const;
    void print() const;
};