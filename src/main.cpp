#include "Benchmark.hpp"
#include "Dijkstra.hpp"
#include "GraphGenerator.hpp"
#include "GraphList.hpp"
#include "GraphMatrix.hpp"

#include <iostream>
#include <vector>

void printPath(const std::vector<int>& path) {
    for (int i = 0; i < static_cast<int>(path.size()); ++i) {
        if (i > 0) {
            std::cout << " -> ";
        }

        std::cout << path[i];
    }
}

void printDijkstraResult(const DijkstraResult& result) {
    for (int vertex = 0; vertex < static_cast<int>(result.distance.size()); ++vertex) {
        std::cout << "0 -> " << vertex << " = ";

        if (result.distance[vertex] == INF) {
            std::cout << "INF";
        } else {
            std::cout << result.distance[vertex] << ", path: ";
            printPath(buildPath(result, vertex));
        }

        std::cout << '\n';
    }
}

void runDemo() {
    GraphList listGraph(5);
    GraphMatrix matrixGraph(5);

    listGraph.addEdge(0, 1, 7);
    listGraph.addEdge(0, 2, 3);
    listGraph.addEdge(1, 3, 4);
    listGraph.addEdge(2, 1, 2);
    listGraph.addEdge(2, 3, 10);
    listGraph.addEdge(3, 4, 1);

    matrixGraph.addEdge(0, 1, 7);
    matrixGraph.addEdge(0, 2, 3);
    matrixGraph.addEdge(1, 3, 4);
    matrixGraph.addEdge(2, 1, 2);
    matrixGraph.addEdge(2, 3, 10);
    matrixGraph.addEdge(3, 4, 1);

    std::cout << "Graph represented by adjacency list:\n";
    listGraph.print();

    std::cout << "\nGraph represented by adjacency matrix:\n";
    matrixGraph.print();

    std::cout << "\nDijkstra for adjacency list:\n";
    DijkstraResult listResult = dijkstra(listGraph, 0);
    printDijkstraResult(listResult);

    std::cout << "\nDijkstra for adjacency matrix:\n";
    DijkstraResult matrixResult = dijkstra(matrixGraph, 0);
    printDijkstraResult(matrixResult);

    std::cout << "\nRandom graph generated with V=6 and density=25%:\n";
    std::vector<GeneratedEdge> randomEdges = generateRandomEdges(6, 0.25);

    GraphList randomListGraph = buildListGraph(6, randomEdges);
    GraphMatrix randomMatrixGraph = buildMatrixGraph(6, randomEdges);

    std::cout << "\nRandom graph as adjacency list:\n";
    randomListGraph.print();

    std::cout << "\nRandom graph as adjacency matrix:\n";
    randomMatrixGraph.print();
}

int main() {
    int choice = -1;

    while (choice != 0) {
        std::cout << "\nMenu:\n";
        std::cout << "1. Show Dijkstra demo\n";
        std::cout << "2. Run quick benchmark\n";
        std::cout << "3. Run full benchmark\n";
        std::cout << "0. Exit\n";
        std::cout << "Choose option: ";

        std::cin >> choice;

        if (choice == 1) {
            runDemo();
        } else if (choice == 2) {
            runBenchmark(false);
        } else if (choice == 3) {
            runBenchmark(true);
        } else if (choice != 0) {
            std::cout << "Unknown option\n";
        }
    }

    return 0;
}