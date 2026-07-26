// Problem 22: Project Scheduling with Lower-Bound Constraints [Hard]
// Maximum-relaxation Bellman-Ford; own loop (comparison flipped vs. shortest-path).
#include "../common/bellman_ford.hpp"

struct Rule { int u, v; long long d; };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<Rule> rules(m);
    for (auto& r : rules) cin >> r.u >> r.v >> r.d;

    vector<long long> start(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        bool changed = false;
        for (const Rule& r : rules) {
            if (start[r.v] < start[r.u] + r.d) {
                start[r.v] = start[r.u] + r.d;
                changed = true;
                if (i == n) {
                    cout << "IMPOSSIBLE\n";
                    return 0;
                }
            }
        }
        if (!changed) break;
    }

    for (int i = 1; i <= n; i++) {
        cout << start[i] << (i == n ? '\n' : ' ');
    }
    return 0;
}
