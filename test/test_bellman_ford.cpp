#include "../bellman_ford.hpp"

#include <cassert>
#include <iostream>
#include <limits>
#include <vector>

int main() {
    const long long infinity =
        std::numeric_limits<long long>::max() / 4;

    {
        BellmanFordResult r = bellmanFord(5, {
            {0, 1, 6}, {0, 2, 7}, {1, 3, 5},
            {1, 2, -2}, {2, 3, 4}, {2, 4, 1},
            {3, 4, -3}
        }, 0);

        assert(!r.negativeCycle);
        assert((r.distance == std::vector<long long>{0, 6, 4, 8, 5}));
    }

    {
        BellmanFordResult r = bellmanFord(4, {
            {0, 1, 3}, {1, 2, 2}
        }, 0);

        assert(!r.negativeCycle);
        assert(r.distance[0] == 0);
        assert(r.distance[1] == 3);
        assert(r.distance[2] == 5);
        assert(r.distance[3] == infinity);
    }

    {
        BellmanFordResult r = bellmanFord(4, {
            {0, 1, 10}, {0, 2, -1}, {2, 1, 2},
            {2, 3, 4}
        }, 0);

        assert(!r.negativeCycle);
        assert(r.distance[1] == 1);
        assert(r.distance[2] == -1);
        assert(r.distance[3] == 3);
    }

    {
        BellmanFordResult r = bellmanFord(3, {
            {0, 1, 1}, {1, 2, -3}, {2, 1, 1}
        }, 0);

        assert(r.negativeCycle);
    }

    {
        BellmanFordResult r = bellmanFord(5, {
            {0, 1, 2}, {2, 3, 4},
            {3, 4, -2}, {4, 3, 1}
        }, 0);

        assert(!r.negativeCycle);
        assert(r.distance[1] == 2);
        assert(r.distance[2] == infinity);
    }

    {
        BellmanFordResult r = bellmanFord(4, {
            {0, 1, 5}, {1, 2, 7},
            {2, 3, -2}, {0, 3, 20}
        }, 0);

        assert(!r.negativeCycle);
        assert(r.distance[3] == 10);
    }

    std::cout << "Wszystkie testy przeszly pomyslnie.\n";
    return 0;
}
