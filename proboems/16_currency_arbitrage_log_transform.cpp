// Problem 16: Currency Arbitrage with Log Transformation [Hard]
// Floating-point weights, so this uses its own long double relaxation
// loop rather than the long-long-based shared helper.
#include "../common/bellman_ford.hpp"

struct FEdge {
    int u, v;
    long double w;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<FEdge> edges(m);
    for (auto& e : edges) {
        int u, v;
        long double rate;
        cin >> u >> v >> rate;
        e = {u, v, -log(rate)};
    }

    const long double EPS = 1e-15L;
    vector<long double> dist(n + 1, 0.0L);

    for (int i = 1; i <= n; i++) {
        bool changed = false;
        for (const FEdge& e : edges) {
            if (dist[e.v] > dist[e.u] + e.w + EPS) {
                dist[e.v] = dist[e.u] + e.w;
                changed = true;
                if (i == n) {
                    cout << "YES\n";
                    return 0;
                }
            }
        }
        if (!changed) break;
    }

    cout << "NO\n";
    return 0;
}
