// Problem 15: Maximum Score Path with Positive-Cycle Detection [Hard]
#include "../common/bellman_ford.hpp"

// Simple iterative DFS reachability marker.
static void dfsMark(int s, const vector<vector<int>>& g, vector<int>& seen) {
    stack<int> st;
    st.push(s);
    seen[s] = 1;
    while (!st.empty()) {
        int u = st.top(); st.pop();
        for (int v : g[u]) {
            if (!seen[v]) {
                seen[v] = 1;
                st.push(v);
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<Edge> edges(m);
    vector<vector<int>> g(n + 1), rg(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        long long score;
        cin >> u >> v >> score;
        edges[i] = {u, v, -score}; // negate: max-score -> shortest-path
        g[u].push_back(v);
        rg[v].push_back(u);
    }

    vector<int> fromStart(n + 1, 0), toEnd(n + 1, 0);
    dfsMark(1, g, fromStart);
    dfsMark(n, rg, toEnd);

    BellmanFordResult res = bellmanFord(n, edges, {1});

    for (const Edge& e : edges) {
        if (res.dist[e.u] != BF_INF && res.dist[e.v] > res.dist[e.u] + e.w &&
            fromStart[e.u] && toEnd[e.v]) {
            cout << -1 << '\n';
            return 0;
        }
    }

    cout << -res.dist[n] << '\n';
    return 0;
}
