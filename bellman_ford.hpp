#pragma once

#include <limits>
#include <vector>

struct Edge {
    int u;
    int v;
    long long w;
};

struct BellmanFordResult {
    std::vector<long long> distance;
    std::vector<int> parent;
    bool negativeCycle;
};

inline BellmanFordResult bellmanFord(
    int vertexCount,
    const std::vector<Edge>& edges,
    int source
) {
    const long long infinity =
        std::numeric_limits<long long>::max() / 4;

    BellmanFordResult result;
    result.distance.assign(vertexCount, infinity);
    result.parent.assign(vertexCount, -1);
    result.negativeCycle = false;
    result.distance[source] = 0;

    for (int iteration = 1; iteration < vertexCount; ++iteration) {
        bool changed = false;

        for (const Edge& edge : edges) {
            if (result.distance[edge.u] == infinity) {
                continue;
            }

            long long candidate =
                result.distance[edge.u] + edge.w;
            if (candidate < result.distance[edge.v]) {
                result.distance[edge.v] = candidate;
                result.parent[edge.v] = edge.u;
                changed = true;
            }
        }

        if (!changed) {
            break;
        }
    }

    for (const Edge& edge : edges) {
        if (result.distance[edge.u] == infinity) {
            continue;
        }

        if (result.distance[edge.u] + edge.w <
            result.distance[edge.v]) {
            result.negativeCycle = true;
            break;
        }
    }

    return result;
}
