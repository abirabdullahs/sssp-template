// dijkstra.hpp
// ---------------------------------------------------------
// Standard Dijkstra's algorithm (non-negative weights only).
// Used by Problem 23 (Johnson's Algorithm) after edge reweighting.
// ---------------------------------------------------------
#pragma once
#include <bits/stdc++.h>
using namespace std;

struct DijkstraEdge {
    int v;
    long long w; // must be >= 0
};

const long long DIJ_INF = (1LL << 62);

// Single-source Dijkstra using an adjacency list built from
// non-negative edge weights. Returns the distance array (1-indexed).
inline vector<long long> dijkstra(int n, int src,
                                   const vector<vector<DijkstraEdge>>& adj) {
    vector<long long> dist(n + 1, DIJ_INF);
    priority_queue<pair<long long, int>,
                   vector<pair<long long, int>>,
                   greater<pair<long long, int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [du, u] = pq.top();
        pq.pop();
        if (du != dist[u]) continue; // stale entry, skip

        for (const auto& e : adj[u]) {
            if (dist[e.v] > du + e.w) {
                dist[e.v] = du + e.w;
                pq.push({dist[e.v], e.v});
            }
        }
    }
    return dist;
}
