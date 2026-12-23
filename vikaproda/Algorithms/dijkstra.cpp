#include <vector>
#include <tuple>
#include <queue>
#include <functional>
#include <utility>

#include "dijkstra.h"

namespace dijkstra {

std::vector<long long> shortestPaths(
    int n,
    const std::vector<std::tuple<int, int, int>>& edges,
    int start,
    std::vector<int>& parent
) {

    std::vector<std::vector<std::pair<int, long long>>> graph(n);

    // Заполняем граф рёбрами
    for (const auto& [u, v, w] : edges) {
        graph[u].push_back({v, w});
    }

    // Изначально все расстояния бесконечны
    std::vector<long long> dist(n, INF);
    parent.assign(n, -1);
    dist[start] = 0;

    using Node = std::pair<long long, int>;

    std::priority_queue<
        Node,
        std::vector<Node>,
        std::greater<Node>
    > pq;

    pq.push({0, start});

    while (!pq.empty()) {
        auto [currentDist, u] = pq.top();
        pq.pop();

        if (currentDist != dist[u]) {
            continue;
        }
        for (const auto& [v, weight] : graph[u]) {
            long long newDist = currentDist + weight;

            if (newDist < dist[v]) {
                dist[v] = newDist;
                parent[v] = u;
                pq.push({newDist, v});
            }
        }
    }

    return dist;
}

}
