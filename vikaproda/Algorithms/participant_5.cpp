#include "../Participants.h"
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>

// Алгоритм Диница: BFS строит слоистую сеть, DFS ищет в ней блокирующий поток.

namespace participant_5_detail {

struct ResidualEdge {
    int to;
    long long cap;
};

class Dinic {
public:
    explicit Dinic(int n) : adj_(n), level_(n), it_(n) {}

    void AddEdge(int from, int to, long long cap) {
        adj_[from].push_back(static_cast<int>(edges_.size()));
        edges_.push_back({to, cap});
        adj_[to].push_back(static_cast<int>(edges_.size()));
        edges_.push_back({from, 0});
    }

    long long MaxFlow(int s, int t) {
        if (s == t) return 0;
        long long flow = 0;
        while (Bfs(s, t)) {
            std::fill(it_.begin(), it_.end(), 0);
            while (long long pushed = Dfs(s, t))
                flow += pushed;
        }
        return flow;
    }

private:
    bool Bfs(int s, int t) {
        std::fill(level_.begin(), level_.end(), -1);
        std::queue<int> q;
        level_[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int id : adj_[u]) {
                const ResidualEdge& e = edges_[id];
                if (e.cap > 0 && level_[e.to] == -1) {
                    level_[e.to] = level_[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return level_[t] != -1;
    }

    long long Dfs(int s, int t) {
        path_.clear();
        int u = s;
        while (true) {
            if (u == t) {
                long long pushed = std::numeric_limits<long long>::max();
                for (int id : path_)
                    pushed = std::min(pushed, edges_[id].cap);
                for (int id : path_) {
                    edges_[id].cap -= pushed;
                    edges_[id ^ 1].cap += pushed;
                }
                return pushed;
            }
            bool advanced = false;
            for (int& i = it_[u]; i < static_cast<int>(adj_[u].size()); ++i) {
                int id = adj_[u][i];
                const ResidualEdge& e = edges_[id];
                if (e.cap > 0 && level_[e.to] == level_[u] + 1) {
                    path_.push_back(id);
                    u = e.to;
                    advanced = true;
                    break;
                }
            }
            if (advanced) continue;
            if (u == s) return 0;
            int id = path_.back();
            path_.pop_back();
            u = edges_[id ^ 1].to;
            ++it_[u];
        }
    }

    std::vector<ResidualEdge> edges_;
    std::vector<std::vector<int>> adj_;
    std::vector<int> level_;
    std::vector<int> it_;
    std::vector<int> path_;
};

} // namespace participant_5_detail

long long participant_5(const Graph& graph, int source, int sink) {
    if (graph.n <= 0 || source < 0 || source >= graph.n ||
        sink < 0 || sink >= graph.n || source == sink) {
        return 0;
    }

    participant_5_detail::Dinic dinic(graph.n);
    for (const Edge& edge : graph.edges) {
        if (edge.from >= 0 && edge.from < graph.n &&
            edge.to >= 0 && edge.to < graph.n && edge.capacity > 0) {
            dinic.AddEdge(edge.from, edge.to, edge.capacity);
        }
    }
    return dinic.MaxFlow(source, sink);
}
