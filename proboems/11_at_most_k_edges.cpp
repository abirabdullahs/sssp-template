// Problem 11: Shortest Path Using At Most K Edges [Medium]
// Bounded-edge variant: needs a copied-array relaxation, so it uses
// its own loop (built on the same Edge/BF_INF types from the header).
#include "../common/bellman_ford.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, t, K;
    cin >> n >> m >> s >> t >> K;

    vector<Edge> edges(m);
    for (auto& e : edges) cin >> e.u >> e.v >> e.w;

    vector<long long> dist(n + 1, BF_INF);
    dist[s] = 0;

    for (int step = 1; step <= K; step++) {
        vector<long long> next = dist; // carry forward: "at most" allows reuse
        for (const Edge& e : edges) {
            if (dist[e.u] != BF_INF && next[e.v] > dist[e.u] + e.w) {
                next[e.v] = dist[e.u] + e.w;
            }
        }
        dist.swap(next);
    }

    if (dist[t] == BF_INF) cout << -1 << '\n';
    else cout << dist[t] << '\n';
    return 0;
}
