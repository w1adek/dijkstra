#pragma once

#include "Edge.hpp"

#include <vector>

class GraphMatrix {
private:
    int vertices;
    std::vector<std::vector<int>> matrix;

public:
    explicit GraphMatrix(int vertices);

    void addEdge(int from, int to, int weight);
    int getVertices() const;
    std::vector<Edge> getNeighbors(int vertex) const;
    void print() const;
};