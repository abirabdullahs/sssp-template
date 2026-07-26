// Problem 18: Wormholes and Time-Travel Cycle [Medium-Hard]
#include "../common/bellman_ford.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, roads, wormholes;
    cin >> n >> roads >> wormholes;

    vector<Edge> edges;
    edges.reserve(2 * roads + wormholes);

    for (int i = 0; i < roads; i++) {
        int a, b;
        long long t;
        cin >> a >> b >> t;
        edges.push_back({a, b, t});
        edges.push_back({b, a, t});
    }
    for (int i = 0; i < wormholes; i++) {
        int a, b;
        long long t;
        cin >> a >> b >> t;
        edges.push_back({a, b, -t});
    }

    bool found = bellmanFordAnyNegativeCycle(n, edges);
    cout << (found ? "YES\n" : "NO\n");
    return 0;
}
