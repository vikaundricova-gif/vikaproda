#pragma once

#include <tuple>
#include <vector>

namespace dijkstra {
std::vector<double> shortestPaths(
    int n,
    const std::vector<std::tuple<int, int, double>>& edges,
    int start,
    std::vector<int>& parent
);
}
