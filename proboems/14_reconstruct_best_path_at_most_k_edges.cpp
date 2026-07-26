// Problem 14: Reconstruct a Best Path with At Most K Edges [Hard]
#include "../common/bellman_ford.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, t, K;
    cin >> n >> m >> s >> t >> K;

    vector<Edge> edges(m);
    for (auto& e : edges) cin >> e.u >> e.v >> e.w;

    vector<vector<long long>> dp(K + 1, vector<long long>(n + 1, BF_INF));
    vector<vector<int>> parent(K + 1, vector<int>(n + 1, -1));
    dp[0][s] = 0;

    for (int step = 1; step <= K; step++) {
        for (const Edge& e : edges) {
            if (dp[step - 1][e.u] != BF_INF &&
                dp[step][e.v] > dp[step - 1][e.u] + e.w) {
                dp[step][e.v] = dp[step - 1][e.u] + e.w;
                parent[step][e.v] = e.u;
            }
        }
    }

    long long best = BF_INF;
    int bestStep = -1;
    for (int step = 0; step <= K; step++) {
        if (dp[step][t] < best) {
            best = dp[step][t];
            bestStep = step;
        }
    }

    if (best == BF_INF) {
        cout << -1 << '\n';
        return 0;
    }

    vector<int> path;
    int cur = t;
    for (int step = bestStep; step >= 0; step--) {
        path.push_back(cur);
        if (step > 0) cur = parent[step][cur];
    }
    reverse(path.begin(), path.end());

    cout << best << '\n';
    for (int i = 0; i < (int)path.size(); i++) {
        cout << path[i] << (i + 1 == (int)path.size() ? '\n' : ' ');
    }
    return 0;
}
