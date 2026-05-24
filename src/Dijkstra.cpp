#include "Dijkstra.hpp"

#include <algorithm>
#include <functional>
#include <queue>
#include <stdexcept>
#include <utility>

DijkstraResult dijkstra(const GraphList& graph, int start) {
    int vertices = graph.getVertices();

    if (start < 0 || start >= vertices) {
        throw std::out_of_range("Start vertex is outside graph range");
    }

    std::vector<int> distance(vertices, INF);
    std::vector<int> previous(vertices, -1);
    distance[start] = 0;

    std::priority_queue<
        std::pair<int, int>,
        std::vector<std::pair<int, int>>,
        std::greater<std::pair<int, int>>
    > queue;

    queue.push({0, start});

    while (!queue.empty()) {
        int currentDistance = queue.top().first;
        int vertex = queue.top().second;
        queue.pop();

        if (currentDistance > distance[vertex]) {
            continue;
        }

        for (const Edge& edge : graph.getNeighbors(vertex)) {
            int newDistance = currentDistance + edge.weight;

            if (newDistance < distance[edge.to]) {
                distance[edge.to] = newDistance;
                previous[edge.to] = vertex;
                queue.push({newDistance, edge.to});
            }
        }
    }

    return {distance, previous};
}

DijkstraResult dijkstra(const GraphMatrix& graph, int start) {
    int vertices = graph.getVertices();

    if (start < 0 || start >= vertices) {
        throw std::out_of_range("Start vertex is outside graph range");
    }

    std::vector<int> distance(vertices, INF);
    std::vector<int> previous(vertices, -1);
    distance[start] = 0;

    std::priority_queue<
        std::pair<int, int>,
        std::vector<std::pair<int, int>>,
        std::greater<std::pair<int, int>>
    > queue;

    queue.push({0, start});

    while (!queue.empty()) {
        int currentDistance = queue.top().first;
        int vertex = queue.top().second;
        queue.pop();

        if (currentDistance > distance[vertex]) {
            continue;
        }

        for (const Edge& edge : graph.getNeighbors(vertex)) {
            int newDistance = currentDistance + edge.weight;

            if (newDistance < distance[edge.to]) {
                distance[edge.to] = newDistance;
                previous[edge.to] = vertex;
                queue.push({newDistance, edge.to});
            }
        }
    }

    return {distance, previous};
}

std::vector<int> buildPath(const DijkstraResult& result, int target) {
    if (target < 0 || target >= static_cast<int>(result.distance.size())) {
        throw std::out_of_range("Target vertex is outside graph range");
    }

    if (result.distance[target] == INF) {
        return {};
    }

    std::vector<int> path;

    for (int vertex = target; vertex != -1; vertex = result.previous[vertex]) {
        path.push_back(vertex);
    }

    std::reverse(path.begin(), path.end());
    return path;
}