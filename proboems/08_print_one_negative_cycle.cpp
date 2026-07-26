// Problem 08: Print One Negative Cycle [Medium-Hard]
#include "../common/bellman_ford.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<Edge> edges(m);
    for (auto& e : edges) cin >> e.u >> e.v >> e.w;

    BellmanFordCycleInfo info = bellmanFordZeroInit(n, edges);

    if (info.lastUpdatedOnFinalPass == -1) {
        cout << "NO\n";
        return 0;
    }

    // Step back n times to guarantee we're inside the cycle.
    int y = info.lastUpdatedOnFinalPass;
    for (int i = 0; i < n; i++) y = info.parent[y];

    vector<int> cycle;
    for (int cur = y; ; cur = info.parent[cur]) {
        cycle.push_back(cur);
        if (cur == y && cycle.size() > 1) break;
    }
    reverse(cycle.begin(), cycle.end());

    cout << "YES\n";
    for (int i = 0; i < (int)cycle.size(); i++) {
        cout << cycle[i] << (i + 1 == (int)cycle.size() ? '\n' : ' ');
    }
    return 0;
}
