// Problem 19: Difference Constraints Feasibility [Hard]
// xv - xu <= c  =>  edge u -> v with weight c
#include "../common/bellman_ford.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<Edge> edges(m);
    for (auto& e : edges) cin >> e.u >> e.v >> e.w;

    bool infeasible = bellmanFordAnyNegativeCycle(n, edges);
    cout << (infeasible ? "INFEASIBLE\n" : "FEASIBLE\n");
    return 0;
}
