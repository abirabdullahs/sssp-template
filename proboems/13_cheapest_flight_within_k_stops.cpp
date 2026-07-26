// Problem 13: Cheapest Flight Within K Stops [Medium]
#include "../common/bellman_ford.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<Edge> edges(m);
    for (auto& e : edges) cin >> e.u >> e.v >> e.w;

    int src, dst, K;
    cin >> src >> dst >> K;

    vector<long long> dist(n + 1, BF_INF);
    dist[src] = 0;

    int maxEdges = K + 1; // K stops = at most K+1 edges
    for (int step = 1; step <= maxEdges; step++) {
        vector<long long> next = dist;
        for (const Edge& e : edges) {
            if (dist[e.u] != BF_INF && next[e.v] > dist[e.u] + e.w) {
                next[e.v] = dist[e.u] + e.w;
            }
        }
        dist.swap(next);
    }

    if (dist[dst] == BF_INF) cout << -1 << '\n';
    else cout << dist[dst] << '\n';
    return 0;
}
