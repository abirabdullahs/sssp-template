// Problem 05: Multi-Source Bellman-Ford [Easy-Medium]
#include "../common/bellman_ford.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;

    vector<int> sources(k);
    for (int& x : sources) cin >> x;

    vector<Edge> edges(m);
    for (auto& e : edges) cin >> e.u >> e.v >> e.w;

    BellmanFordResult res = bellmanFord(n, edges, sources);

    for (int i = 1; i <= n; i++) {
        if (res.dist[i] == BF_INF) cout << "INF";
        else cout << res.dist[i];
        cout << (i == n ? '\n' : ' ');
    }
    return 0;
}
