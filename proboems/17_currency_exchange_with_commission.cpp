// Problem 17: Currency Exchange with Commission [Hard]
// Maximum-relaxation variant with floating point; own loop.
#include "../common/bellman_ford.hpp"

struct Exchange {
    int u, v;
    long double rate, commission;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s;
    long double V;
    cin >> n >> m >> s >> V;

    vector<Exchange> edges;
    edges.reserve(2 * m);
    for (int i = 0; i < m; i++) {
        int a, b;
        long double rab, cab, rba, cba;
        cin >> a >> b >> rab >> cab >> rba >> cba;
        edges.push_back({a, b, rab, cab});
        edges.push_back({b, a, rba, cba});
    }

    const long double EPS = 1e-12L;
    vector<long double> amount(n + 1, 0.0L);
    amount[s] = V;

    for (int i = 1; i <= n; i++) {
        bool changed = false;
        for (const Exchange& e : edges) {
            if (amount[e.u] > e.commission + EPS) {
                long double candidate = (amount[e.u] - e.commission) * e.rate;
                if (candidate > amount[e.v] + EPS) {
                    amount[e.v] = candidate;
                    changed = true;
                    if (i == n) {
                        cout << "YES\n";
                        return 0;
                    }
                }
            }
        }
        if (!changed) break;
    }

    cout << "NO\n";
    return 0;
}
