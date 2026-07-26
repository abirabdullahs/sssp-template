// Problem 07: Detect Any Negative Cycle in the Graph [Medium]
#include "../common/bellman_ford.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<Edge> edges(m);
    for (auto& e : edges) cin >> e.u >> e.v >> e.w;

    bool found = bellmanFordAnyNegativeCycle(n, edges);
    cout << (found ? "YES\n" : "NO\n");
    return 0;
}
