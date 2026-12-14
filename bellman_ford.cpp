#include "bellman_ford.hpp"

#include <iostream>
#include <limits>
#include <vector>

int main() {
    int vertexCount;
    int edgeCount;
    int source;

    if (!(std::cin >> vertexCount >> edgeCount >> source)) {
        std::cerr << "Blad: format danych: n m s\n";
        return 1;
    }

    if (vertexCount <= 0 || edgeCount < 0 ||
        source < 0 || source >= vertexCount) {
        std::cerr << "Blad: niepoprawne n, m lub s\n";
        return 1;
    }

    std::vector<Edge> edges;
    edges.reserve(edgeCount);

    for (int i = 0; i < edgeCount; ++i) {
        Edge edge;
        if (!(std::cin >> edge.u >> edge.v >> edge.w) ||
            edge.u < 0 || edge.u >= vertexCount ||
            edge.v < 0 || edge.v >= vertexCount) {
            std::cerr << "Blad: niepoprawna krawedz\n";
            return 1;
        }
        edges.push_back(edge);
    }

    BellmanFordResult result =
        bellmanFord(vertexCount, edges, source);

    if (result.negativeCycle) {
        std::cout << "NEGATIVE_CYCLE\n";
        return 0;
    }

    const long long infinity =
        std::numeric_limits<long long>::max() / 4;

    std::cout << "DISTANCES\n";
    for (int vertex = 0; vertex < vertexCount; ++vertex) {
        if (result.distance[vertex] == infinity) {
            std::cout << vertex << " INF\n";
        } else {
            std::cout << vertex << " " << result.distance[vertex]
                      << "\n";
        }
    }

    std::cout << "PARENTS\n";
    for (int vertex = 0; vertex < vertexCount; ++vertex) {
        std::cout << vertex << " " << result.parent[vertex]
                  << "\n";
    }

    return 0;
}
