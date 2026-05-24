#include "GraphList.hpp"

#include <iostream>
#include <stdexcept>

GraphList::GraphList(int vertices) : vertices(vertices), adjacencyList(vertices) {
    if (vertices <= 0) {
        throw std::invalid_argument("Number of vertices must be positive");
    }
}

void GraphList::addEdge(int from, int to, int weight) {
    if (from < 0 || from >= vertices || to < 0 || to >= vertices) {
        throw std::out_of_range("Vertex number is outside graph range");
    }

    if (weight < 0) {
        throw std::invalid_argument("Dijkstra algorithm requires positive weights");
    }

    adjacencyList[from].push_back({to, weight});
}

int GraphList::getVertices() const {
    return vertices;
}

const std::vector<Edge>& GraphList::getNeighbors(int vertex) const {
    if (vertex < 0 || vertex >= vertices) {
        throw std::out_of_range("Vertex number is outside graph range");
    }

    return adjacencyList[vertex];
}

void GraphList::print() const {
    for (int vertex = 0; vertex < vertices; ++vertex) {
        std::cout << vertex << ": ";

        for (const Edge& edge : adjacencyList[vertex]) {
            std::cout << edge.to << "(" << edge.weight << ") ";
        }

        std::cout << '\n';
    }
}