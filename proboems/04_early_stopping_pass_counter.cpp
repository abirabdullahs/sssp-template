// Problem 04: Early-Stopping Pass Counter [Easy]
// This one needs the pass count itself, so it runs its own loop
// (same relaxation rule as bellmanFord()) instead of the shared helper.
#include "../common/bellman_ford.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s;
    cin >> n >> m >> s;

    vector<Edge> edges(m);
    for (auto& e : edges) cin >> e.u >> e.v >> e.w;

    vector<long long> dist(n + 1, BF_INF);
    dist[s] = 0;

    int passes = 0;
    for (int i = 1; i <= n - 1; i++) {
        bool changed = false;
        passes++;
        for (const Edge& e : edges) {
            if (dist[e.u] != BF_INF && dist[e.v] > dist[e.u] + e.w) {
                dist[e.v] = dist[e.u] + e.w;
                changed = true;
            }
        }
        if (!changed) break;
    }

    cout << passes << '\n';
    for (int i = 1; i <= n; i++) {
        if (dist[i] == BF_INF) cout << "INF";
        else cout << dist[i];
        cout << (i == n ? '\n' : ' ');
    }
    return 0;
}
