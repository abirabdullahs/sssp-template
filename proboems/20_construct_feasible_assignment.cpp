// Problem 20: Construct One Feasible Assignment [Hard]
// Needs the final distance values themselves (not just YES/NO),
// so it keeps its own zero-init loop.
#include "../common/bellman_ford.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<Edge> edges(m);
    for (auto& e : edges) cin >> e.u >> e.v >> e.w;

    vector<long long> x(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        bool changed = false;
        for (const Edge& e : edges) {
            if (x[e.v] > x[e.u] + e.w) {
                x[e.v] = x[e.u] + e.w;
                changed = true;
                if (i == n) {
                    cout << "INFEASIBLE\n";
                    return 0;
                }
            }
        }
        if (!changed) break;
    }

    for (int i = 1; i <= n; i++) {
        cout << x[i] << (i == n ? '\n' : ' ');
    }
    return 0;
}
