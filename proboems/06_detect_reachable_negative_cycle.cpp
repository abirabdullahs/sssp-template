// Problem 06: Detect a Reachable Negative Cycle [Medium]
#include "../common/bellman_ford.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s;
    cin >> n >> m >> s;

    vector<Edge> edges(m);
    for (auto& e : edges) cin >> e.u >> e.v >> e.w;

    BellmanFordResult res = bellmanFord(n, edges, {s});

    cout << (res.negativeCycleReachable ? "YES\n" : "NO\n");
    return 0;
}
