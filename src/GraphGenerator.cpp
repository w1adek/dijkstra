#include "GraphGenerator.hpp"

#include <algorithm>
#include <cmath>
#include <random>
#include <stdexcept>
#include <utility>

std::vector<GeneratedEdge> generateRandomEdges(
    int vertices,
    double density,
    int minWeight,
    int maxWeight
) {
    if (vertices <= 0) {
        throw std::invalid_argument("Number of vertices must be positive");
    }

    if (density < 0.0 || density > 1.0) {
        throw std::invalid_argument("Density must be between 0 and 1");
    }

    if (minWeight < 0 || maxWeight < minWeight) {
        throw std::invalid_argument("Invalid weight range");
    }

    std::vector<std::pair<int, int>> possibleEdges;

    for (int from = 0; from < vertices; ++from) {
        for (int to = 0; to < vertices; ++to) {
            if (from != to) {
                possibleEdges.push_back({from, to});
            }
        }
    }

    std::random_device randomDevice;
    std::mt19937 generator(randomDevice());

    std::shuffle(possibleEdges.begin(), possibleEdges.end(), generator);

    int maxEdges = static_cast<int>(possibleEdges.size());
    int edgesToGenerate = static_cast<int>(std::round(density * maxEdges));

    std::uniform_int_distribution<int> weightDistribution(minWeight, maxWeight);

    std::vector<GeneratedEdge> edges;

    for (int i = 0; i < edgesToGenerate; ++i) {
        int from = possibleEdges[i].first;
        int to = possibleEdges[i].second;
        int weight = weightDistribution(generator);

        edges.push_back({from, to, weight});
    }

    return edges;
}

GraphList buildListGraph(int vertices, const std::vector<GeneratedEdge>& edges) {
    GraphList graph(vertices);

    for (const GeneratedEdge& edge : edges) {
        graph.addEdge(edge.from, edge.to, edge.weight);
    }

    return graph;
}

GraphMatrix buildMatrixGraph(int vertices, const std::vector<GeneratedEdge>& edges) {
    GraphMatrix graph(vertices);

    for (const GeneratedEdge& edge : edges) {
        graph.addEdge(edge.from, edge.to, edge.weight);
    }

    return graph;
}