// Problem 09: Mark Vertices Affected by Negative Cycles [Hard]
#include "../common/bellman_ford.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s;
    cin >> n >> m >> s;

    vector<Edge> edges(m);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        adj[edges[i].u].push_back(edges[i].v);
    }

    BellmanFordResult res = bellmanFord(n, edges, {s});

    // Seed: any edge that still relaxes marks its endpoint as "bad".
    vector<int> seeds;
    for (const Edge& e : edges) {
        if (res.dist[e.u] != BF_INF && res.dist[e.v] > res.dist[e.u] + e.w) {
            seeds.push_back(e.v);
        }
    }
    vector<int> bad = propagateBadVertices(n, adj, seeds);

    for (int i = 1; i <= n; i++) {
        if (bad[i]) cout << "-INF";
        else if (res.dist[i] == BF_INF) cout << "INF";
        else cout << res.dist[i];
        cout << (i == n ? '\n' : ' ');
    }
    return 0;
}
