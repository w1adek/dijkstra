#include "Benchmark.hpp"

#include "Dijkstra.hpp"
#include "GraphGenerator.hpp"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace {

double measureListTime(const GraphList& graph) {
    auto start = std::chrono::high_resolution_clock::now();
    DijkstraResult result = dijkstra(graph, 0);
    auto end = std::chrono::high_resolution_clock::now();

    if (result.distance.empty()) {
        throw std::runtime_error("Dijkstra returned empty result");
    }

    std::chrono::duration<double, std::milli> duration = end - start;
    return duration.count();
}

double measureMatrixTime(const GraphMatrix& graph) {
    auto start = std::chrono::high_resolution_clock::now();
    DijkstraResult result = dijkstra(graph, 0);
    auto end = std::chrono::high_resolution_clock::now();

    if (result.distance.empty()) {
        throw std::runtime_error("Dijkstra returned empty result");
    }

    std::chrono::duration<double, std::milli> duration = end - start;
    return duration.count();
}

std::string outputFileName(bool fullBenchmark) {
    if (fullBenchmark) {
        return "results/results.csv";
    }

    return "results/quick_results.csv";
}

}  // namespace

void runBenchmark(bool fullBenchmark) {
    std::vector<int> vertexCounts;
    std::vector<double> densities;
    int repetitions;

    if (fullBenchmark) {
        vertexCounts = {10, 50, 100, 500, 1000};
        densities = {0.25, 0.50, 0.75, 1.00};
        repetitions = 100;
    } else {
        vertexCounts = {10, 50, 100};
        densities = {0.25, 0.50};
        repetitions = 5;
    }

    std::filesystem::create_directories("results");

    std::ofstream file(outputFileName(fullBenchmark));
    if (!file) {
        throw std::runtime_error("Could not open benchmark output file");
    }

    file << "representation,vertices,density,average_time_ms\n";
    file << std::fixed << std::setprecision(6);

    for (int vertices : vertexCounts) {
        for (double density : densities) {
            double listTimeSum = 0.0;
            double matrixTimeSum = 0.0;

            for (int repetition = 0; repetition < repetitions; ++repetition) {
                std::vector<GeneratedEdge> edges = generateRandomEdges(vertices, density);

                GraphList listGraph = buildListGraph(vertices, edges);
                GraphMatrix matrixGraph = buildMatrixGraph(vertices, edges);

                listTimeSum += measureListTime(listGraph);
                matrixTimeSum += measureMatrixTime(matrixGraph);
            }

            double listAverage = listTimeSum / repetitions;
            double matrixAverage = matrixTimeSum / repetitions;

            file << "list," << vertices << ',' << density << ',' << listAverage << '\n';
            file << "matrix," << vertices << ',' << density << ',' << matrixAverage << '\n';

            std::cout << "Finished V=" << vertices
                      << ", density=" << density
                      << '\n';
        }
    }

    std::cout << "Benchmark results saved to " << outputFileName(fullBenchmark) << '\n';
}