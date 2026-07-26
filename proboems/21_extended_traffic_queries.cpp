// Problem 21: Extended Traffic Queries [Hard]
#include "../common/bellman_ford.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> b(n + 1);
    for (int i = 1; i <= n; i++) cin >> b[i];

    int m;
    cin >> m;
    vector<Edge> edges(m);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        long long d = b[v] - b[u];
        edges[i] = {u, v, d * d * d};
        adj[u].push_back(v);
    }

    BellmanFordResult res = bellmanFord(n, edges, {1});

    vector<int> seeds;
    for (const Edge& e : edges) {
        if (res.dist[e.u] != BF_INF && res.dist[e.v] > res.dist[e.u] + e.w) {
            seeds.push_back(e.v);
        }
    }
    vector<int> bad = propagateBadVertices(n, adj, seeds);

    int q;
    cin >> q;
    while (q--) {
        int v;
        cin >> v;
        if (res.dist[v] == BF_INF || res.dist[v] < 3 || bad[v]) cout << "?\n";
        else cout << res.dist[v] << '\n';
    }
    return 0;
}
