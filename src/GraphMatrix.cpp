#include "GraphMatrix.hpp"

#include <iostream>
#include <stdexcept>

namespace {
const int NO_EDGE = -1;
}

GraphMatrix::GraphMatrix(int vertices) : vertices(vertices), matrix(vertices, std::vector<int>(vertices, NO_EDGE)) {
    if (vertices <= 0) {
        throw std::invalid_argument("Number of vertices must be positive");
    }
}

void GraphMatrix::addEdge(int from, int to, int weight) {
    if (from < 0 || from >= vertices || to < 0 || to >= vertices) {
        throw std::out_of_range("Vertex number is outside graph range");
    }

    if (weight < 0) {
        throw std::invalid_argument("Dijkstra algorithm requires positive weights");
    }

    matrix[from][to] = weight;
}

int GraphMatrix::getVertices() const {
    return vertices;
}

std::vector<Edge> GraphMatrix::getNeighbors(int vertex) const {
    if (vertex < 0 || vertex >= vertices) {
        throw std::out_of_range("Vertex number is outside graph range");
    }

    std::vector<Edge> neighbors;

    for (int to = 0; to < vertices; ++to) {
        if (matrix[vertex][to] != NO_EDGE) {
            neighbors.push_back({to, matrix[vertex][to]});
        }
    }

    return neighbors;
}

void GraphMatrix::print() const {
    for (int from = 0; from < vertices; ++from) {
        for (int to = 0; to < vertices; ++to) {
            if (matrix[from][to] == NO_EDGE) {
                std::cout << "- ";
            } else {
                std::cout << matrix[from][to] << ' ';
            }
        }

        std::cout << '\n';
    }
}