// Problem 03: Reconstruct a Shortest Path [Easy-Medium]
#include "../common/bellman_ford.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, t;
    cin >> n >> m >> s >> t;

    vector<Edge> edges(m);
    for (auto& e : edges) cin >> e.u >> e.v >> e.w;

    BellmanFordResult res = bellmanFord(n, edges, {s}, /*trackParent=*/true);

    if (res.dist[t] == BF_INF) {
        cout << -1 << '\n';
        return 0;
    }

    vector<int> path;
    for (int cur = t; cur != -1; cur = res.parent[cur]) {
        path.push_back(cur);
        if (cur == s) break;
    }

    if (path.back() != s) {
        cout << -1 << '\n';
        return 0;
    }

    reverse(path.begin(), path.end());
    cout << res.dist[t] << '\n';
    for (int i = 0; i < (int)path.size(); i++) {
        cout << path[i] << (i + 1 == (int)path.size() ? '\n' : ' ');
    }
    return 0;
}
