#include "dijkstra.h"

#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

namespace dijkstra {

std::vector<double> shortestPaths(
    int n,
    const std::vector<std::tuple<int, int, double>>& edges,
    int start,
    std::vector<int>& parent
) {
    std::vector<std::vector<std::pair<int, double>>> graph(n);

    // Формируем список смежности из переданных рёбер.
    for (const auto& [u, v, weight] : edges) {
        if (u >= 0 && u < n && v >= 0 && v < n && weight >= 0.0) {
            graph[u].push_back({v, weight});
        }
    }

    const double INF = std::numeric_limits<double>::infinity();
    std::vector<double> dist(n, INF);
    parent.assign(n, -1);
    dist[start] = 0.0;

    using Node = std::pair<double, int>;
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pq;
    pq.push({0.0, start});

    while (!pq.empty()) {
        auto [currentDist, u] = pq.top();
        pq.pop();

        if (currentDist != dist[u]) {
            continue;
        }

        for (const auto& [v, weight] : graph[u]) {
            const double newDist = currentDist + weight;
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
