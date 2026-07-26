// Problem 12: Shortest Path Using Exactly K Edges [Medium]
#include "../common/bellman_ford.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, t, K;
    cin >> n >> m >> s >> t >> K;

    vector<Edge> edges(m);
    for (auto& e : edges) cin >> e.u >> e.v >> e.w;

    vector<long long> prev(n + 1, BF_INF);
    prev[s] = 0;

    for (int step = 1; step <= K; step++) {
        vector<long long> cur(n + 1, BF_INF); // "exactly": each layer restarts at INF
        for (const Edge& e : edges) {
            if (prev[e.u] != BF_INF && cur[e.v] > prev[e.u] + e.w) {
                cur[e.v] = prev[e.u] + e.w;
            }
        }
        prev.swap(cur);
    }

    if (prev[t] == BF_INF) cout << -1 << '\n';
    else cout << prev[t] << '\n';
    return 0;
}
