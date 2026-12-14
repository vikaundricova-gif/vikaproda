#include "../Participants.h"
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>

long long participant_2(const Graph& graph, int source, int sink) {
    int n = graph.n;
    if (source == sink) return 0;

    std::vector<std::vector<long long>> capacity(n, std::vector<long long>(n, 0));

    for (const auto& edge : graph.edges) {
        capacity[edge.from][edge.to] += edge.capacity;
    }

    long long maxFlow = 0;

    while (true) {
        std::vector<int> parent(n, -1);
        std::queue<int> q;

        q.push(source);
        parent[source] = source;

        while (!q.empty() && parent[sink] == -1) {
            int v = q.front();
            q.pop();

            for (int u = 0; u < n; u++) {
                if (parent[u] == -1 && capacity[v][u] > 0) {
                    parent[u] = v;
                    q.push(u);
                }
            }
        }

        if (parent[sink] == -1) break;

        long long flow = LLONG_MAX;

        for (int v = sink; v != source; v = parent[v]) {
            int u = parent[v];
            flow = std::min(flow, capacity[u][v]);
        }

        for (int v = sink; v != source; v = parent[v]) {
            int u = parent[v];
            capacity[u][v] -= flow;
            capacity[v][u] += flow;
        }

        maxFlow += flow;
    }

    return maxFlow;
}
