// Problem 10: Classify One Destination: Finite, Impossible, or -Infinity [Hard]
#include "../common/bellman_ford.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, t;
    cin >> n >> m >> s >> t;

    vector<Edge> edges(m);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        adj[edges[i].u].push_back(edges[i].v);
    }

    BellmanFordResult res = bellmanFord(n, edges, {s});

    vector<int> seeds;
    for (const Edge& e : edges) {
        if (res.dist[e.u] != BF_INF && res.dist[e.v] > res.dist[e.u] + e.w) {
            seeds.push_back(e.v);
        }
    }
    vector<int> bad = propagateBadVertices(n, adj, seeds);

    if (bad[t]) cout << "-Infinity\n";
    else if (res.dist[t] == BF_INF) cout << "Impossible\n";
    else cout << res.dist[t] << '\n';
    return 0;
}
