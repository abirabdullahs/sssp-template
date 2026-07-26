// bellman_ford.hpp
// ---------------------------------------------------------
// Core Bellman-Ford algorithm, shared by every problem file.
// Include this header and call the function(s) you need.
// ---------------------------------------------------------
#pragma once
#include <bits/stdc++.h>
using namespace std;

// Basic directed weighted edge used across all problems.
struct Edge {
    int u, v;
    long long w;
};

// Safe "infinity" for long long distances (avoids overflow on relax).
const long long BF_INF = (1LL << 62);

// Result bundle returned by the generic bellmanFord() call below.
struct BellmanFordResult {
    vector<long long> dist;     // shortest distance from source(s)
    vector<int> parent;         // parent[v] = predecessor of v on the shortest path (only if trackParent = true)
    bool negativeCycleReachable = false; // true if a negative cycle reachable from the source(s) exists
};

// Standard single/multi-source Bellman-Ford.
//   n            -> number of vertices (1-indexed, vertices 1..n)
//   edges        -> flat edge list
//   sources      -> one or more source vertices (dist = 0 for each)
//   trackParent  -> set true if you need to reconstruct a path
//
// Runs n-1 relaxation passes (with early-stop), then does ONE extra
// pass to detect whether a negative cycle reachable from the given
// source(s) still allows further relaxation.
inline BellmanFordResult bellmanFord(int n, const vector<Edge>& edges,
                                      const vector<int>& sources,
                                      bool trackParent = false) {
    BellmanFordResult res;
    res.dist.assign(n + 1, BF_INF);
    if (trackParent) res.parent.assign(n + 1, -1);

    for (int s : sources) res.dist[s] = 0;

    for (int i = 1; i <= n - 1; i++) {
        bool changed = false;
        for (const Edge& e : edges) {
            if (res.dist[e.u] != BF_INF && res.dist[e.v] > res.dist[e.u] + e.w) {
                res.dist[e.v] = res.dist[e.u] + e.w;
                if (trackParent) res.parent[e.v] = e.u;
                changed = true;
            }
        }
        if (!changed) break;
    }

    // Extra pass: if anything still relaxes, a negative cycle is reachable.
    for (const Edge& e : edges) {
        if (res.dist[e.u] != BF_INF && res.dist[e.v] > res.dist[e.u] + e.w) {
            res.negativeCycleReachable = true;
            break;
        }
    }
    return res;
}

// "Any negative cycle anywhere in the graph" version.
// Uses the super-source trick: start every vertex at distance 0
// (equivalent to adding a zero-weight edge from an imaginary source
// to every vertex), then run exactly n passes. If pass n still
// relaxes an edge, some component contains a negative cycle.
inline bool bellmanFordAnyNegativeCycle(int n, const vector<Edge>& edges) {
    vector<long long> dist(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        bool changed = false;
        for (const Edge& e : edges) {
            if (dist[e.v] > dist[e.u] + e.w) {
                dist[e.v] = dist[e.u] + e.w;
                changed = true;
                if (i == n) return true;
            }
        }
        if (!changed) break;
    }
    return false;
}

// Bellman-Ford variant (all-zero init, n passes) that ALSO returns the
// distance array and the parent array, and tells you the last vertex
// updated on pass n (useful to reconstruct one negative cycle, or to
// seed a "bad vertex" propagation for -INF classification problems).
struct BellmanFordCycleInfo {
    vector<long long> dist;
    vector<int> parent;
    int lastUpdatedOnFinalPass = -1;
};

inline BellmanFordCycleInfo bellmanFordZeroInit(int n, const vector<Edge>& edges) {
    BellmanFordCycleInfo info;
    info.dist.assign(n + 1, 0);
    info.parent.assign(n + 1, -1);

    for (int i = 1; i <= n; i++) {
        bool changed = false;
        for (const Edge& e : edges) {
            if (info.dist[e.v] > info.dist[e.u] + e.w) {
                info.dist[e.v] = max(-(1LL << 60), info.dist[e.u] + e.w);
                info.parent[e.v] = e.u;
                changed = true;
                if (i == n) info.lastUpdatedOnFinalPass = e.v;
            }
        }
        if (!changed) break;
    }
    return info;
}

// Propagate "negative-cycle affected" status forward through the graph.
// Give it the seed vertices that are directly on/adjacent to a
// negative cycle; it BFS-marks every descendant as "bad" (-INF).
inline vector<int> propagateBadVertices(int n, const vector<vector<int>>& adj,
                                         const vector<int>& seedBad) {
    vector<int> bad(n + 1, 0);
    queue<int> q;
    for (int v : seedBad) {
        if (!bad[v]) { bad[v] = 1; q.push(v); }
    }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            if (!bad[v]) { bad[v] = 1; q.push(v); }
        }
    }
    return bad;
}
