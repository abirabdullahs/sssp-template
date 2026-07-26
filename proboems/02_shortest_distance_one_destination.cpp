// Problem 02: Shortest Distance to One Destination [Easy]
#include "../common/bellman_ford.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, t;
    cin >> n >> m >> s >> t;

    vector<Edge> edges(m);
    for (auto& e : edges) cin >> e.u >> e.v >> e.w;

    BellmanFordResult res = bellmanFord(n, edges, {s});

    if (res.dist[t] == BF_INF) cout << -1 << '\n';
    else cout << res.dist[t] << '\n';
    return 0;
}
