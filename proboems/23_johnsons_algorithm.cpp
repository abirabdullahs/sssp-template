// Problem 23: Johnson's Algorithm for All-Pairs Shortest Paths [Very Hard]
// Phase 1 uses Bellman-Ford (common/bellman_ford.hpp) to compute potentials.
// Phase 2 reweights edges and runs Dijkstra (common/dijkstra.hpp) from every vertex.
#include "../common/bellman_ford.hpp"
#include "../common/dijkstra.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<Edge> edges(m);
    for (auto& e : edges) cin >> e.u >> e.v >> e.w;

    // Phase 1: super-source Bellman-Ford to get potentials h[v],
    // and detect a negative cycle anywhere in the graph.
    vector<long long> h(n + 1, 0);
    bool negCycle = false;
    for (int i = 1; i <= n; i++) {
        bool changed = false;
        for (const Edge& e : edges) {
            if (h[e.v] > h[e.u] + e.w) {
                h[e.v] = h[e.u] + e.w;
                changed = true;
                if (i == n) { negCycle = true; break; }
            }
        }
        if (negCycle) break;
        if (!changed) break;
    }

    if (negCycle) {
        cout << "NEGATIVE CYCLE\n";
        return 0;
    }

    // Phase 2: reweight edges to be nonnegative, build adjacency list.
    vector<vector<DijkstraEdge>> adj(n + 1);
    for (const Edge& e : edges) {
        long long nw = e.w + h[e.u] - h[e.v];
        adj[e.u].push_back({e.v, nw});
    }

    // Run Dijkstra from every source and undo the reweighting.
    for (int s = 1; s <= n; s++) {
        vector<long long> d = dijkstra(n, s, adj);
        for (int v = 1; v <= n; v++) {
            if (d[v] == DIJ_INF) cout << "INF";
            else cout << d[v] - h[s] + h[v];
            cout << (v == n ? '\n' : ' ');
        }
    }
    return 0;
}
