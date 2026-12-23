#pragma once

#include <vector>
#include <tuple>
#include <limits>

constexpr long long INF =
    std::numeric_limits<long long>::max() / 4;

namespace dijkstra {
std::vector<long long> shortestPaths(
    int n,
    const std::vector<std::tuple<int, int, int>>& edges,
    int start,
    std::vector<int>& parent
);
}
