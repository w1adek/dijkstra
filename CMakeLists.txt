cmake_minimum_required(VERSION 3.16)

project(graphs_project LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(graphs
    src/main.cpp
    src/GraphList.cpp
    src/GraphMatrix.cpp
    src/Dijkstra.cpp
    src/GraphGenerator.cpp
    src/Benchmark.cpp
)

target_include_directories(graphs PRIVATE include)