// Problem 01: Basic Shortest Distances with Negative Edges [Easy]
// Uses the shared bellmanFord() from common/bellman_ford.hpp
#include "../common/bellman_ford.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, src;
    cin >> n >> m >> src;

    vector<Edge> edges(m);
    for (auto& e : edges) cin >> e.u >> e.v >> e.w;

    BellmanFordResult res = bellmanFord(n, edges, {src});

    for (int i = 1; i <= n; i++) {
        if (res.dist[i] == BF_INF) cout << "INF";
        else cout << res.dist[i];
        cout << (i == n ? '\n' : ' ');
    }
    return 0;
}
