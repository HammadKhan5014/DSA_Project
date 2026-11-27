#pragma once
#include "../ds/Graph.hpp"
#include "../ds/DynamicArray.hpp"
#include "../ds/MinHeap.hpp"
#include "../ds/UnionFind.hpp"
#include <string>
#include <limits>
#include <iostream>
#include <iomanip>

// Priority queue entry for Dijkstra / Prim
struct PQEntry {
    double dist;
    int    node;
    bool operator<(const PQEntry& o) const { return dist < o.dist; }
    bool operator>(const PQEntry& o) const { return dist > o.dist; }
};

// ── BFS ──────────────────────────────────────────────────────────────────
// Returns visited nodes in BFS order starting from src
inline DynamicArray<int> bfs(const Graph& g, int src) {
    DynamicArray<int> visited;
    DynamicArray<bool> seen(g.num_nodes(), false);
    // Simple array-based queue
    DynamicArray<int> queue;
    queue.push_back(src);
    seen[src] = true;
    int head = 0;
    while (head < queue.size()) {
        int u = queue[head++];
        visited.push_back(u);
        for (int i = 0; i < g.neighbors(u).size(); ++i) {
            int v = g.neighbors(u)[i].to;
            if (!seen[v]) { seen[v] = true; queue.push_back(v); }
        }
    }
    return visited;
}

// ── DFS ──────────────────────────────────────────────────────────────────
static void dfs_(const Graph& g, int u, DynamicArray<bool>& seen,
                 DynamicArray<int>& visited) {
    seen[u] = true; visited.push_back(u);
    for (int i = 0; i < g.neighbors(u).size(); ++i) {
        int v = g.neighbors(u)[i].to;
        if (!seen[v]) dfs_(g, v, seen, visited);
    }
}
inline DynamicArray<int> dfs(const Graph& g, int src) {
    DynamicArray<int>  visited;
    DynamicArray<bool> seen(g.num_nodes(), false);
    dfs_(g, src, seen, visited);
    return visited;
}

// Find connected components (above threshold); returns vector of component vectors
inline DynamicArray<DynamicArray<int>> find_components(const Graph& g) {
    DynamicArray<DynamicArray<int>> comps;
    DynamicArray<bool> seen(g.num_nodes(), false);
    for (int i = 0; i < g.num_nodes(); ++i) {
        if (!seen[i]) {
            DynamicArray<int> comp = bfs(g, i);
            for (int j = 0; j < comp.size(); ++j) seen[comp[j]] = true;
            comps.push_back(comp);
        }
    }
    return comps;
}

// ── Dijkstra ─────────────────────────────────────────────────────────────
// Returns (distances[], prev[]) from src; prev[v]=-1 if unreachable or start
struct DijkResult {
    DynamicArray<double> dist;
    DynamicArray<int>    prev;
};
inline DijkResult dijkstra(const Graph& g, int src) {
    int n = g.num_nodes();
    const double INF = std::numeric_limits<double>::infinity();
    DijkResult res;
    res.dist.resize(n, INF);
    res.prev.resize(n, -1);
    res.dist[src] = 0.0;

    MinHeap<PQEntry> pq;
    pq.insert({0.0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.extract_min();
        if (d > res.dist[u]) continue; // stale entry
        for (int i = 0; i < g.neighbors(u).size(); ++i) {
            auto [v, w] = g.neighbors(u)[i];
            double nd = res.dist[u] + w;
            if (nd < res.dist[v]) {
                res.dist[v] = nd; res.prev[v] = u;
                pq.insert({nd, v});
            }
        }
    }
    return res;
}

// Reconstruct path from dijkstra result
inline DynamicArray<int> get_path(const DijkResult& res, int dst) {
    DynamicArray<int> path;
    for (int v = dst; v != -1; v = res.prev[v]) path.push_back(v);
    // reverse
    for (int i = 0, j = path.size()-1; i < j; ++i, --j) {
        int t = path[i]; path[i] = path[j]; path[j] = t;
    }
    return path;
}

// ── Kruskal's MST ─────────────────────────────────────────────────────────
struct MSTEdge { int u, v; double weight; };
inline DynamicArray<MSTEdge> kruskal(const Graph& g) {
    int n = g.num_nodes();
    // Collect all undirected edges (avoid duplicates)
    DynamicArray<MSTEdge> edges;
    DynamicArray<bool> added(n*n, false); // simple dedup for small n
    for (int u = 0; u < n; ++u) {
        for (int i = 0; i < g.neighbors(u).size(); ++i) {
            int v = g.neighbors(u)[i].to;
            double w = g.neighbors(u)[i].weight;
            if (u < v) edges.push_back({u, v, w});
        }
    }
    // Sort edges by weight (insertion sort for simplicity; merge sort for large)
    for (int i = 1; i < edges.size(); ++i) {
        MSTEdge key = edges[i]; int j = i-1;
        while (j >= 0 && edges[j].weight > key.weight) { edges[j+1]=edges[j]; --j; }
        edges[j+1] = key;
    }
    UnionFind uf(n);
    DynamicArray<MSTEdge> mst;
    for (int i = 0; i < edges.size() && mst.size() < n-1; ++i) {
        if (uf.unite(edges[i].u, edges[i].v))
            mst.push_back(edges[i]);
    }
    return mst;
}

// ── Prim's MST ────────────────────────────────────────────────────────────
inline DynamicArray<MSTEdge> prim(const Graph& g) {
    int n = g.num_nodes();
    const double INF = std::numeric_limits<double>::infinity();
    DynamicArray<double> key(n, INF);
    DynamicArray<int>    parent(n, -1);
    DynamicArray<bool>   inMST(n, false);
    key[0] = 0.0;

    MinHeap<PQEntry> pq;
    pq.insert({0.0, 0});

    DynamicArray<MSTEdge> mst;
    while (!pq.empty()) {
        auto [d, u] = pq.extract_min();
        if (inMST[u]) continue;
        inMST[u] = true;
        if (parent[u] != -1) mst.push_back({parent[u], u, d});

        for (int i = 0; i < g.neighbors(u).size(); ++i) {
            int v = g.neighbors(u)[i].to;
            double w = g.neighbors(u)[i].weight;
            if (!inMST[v] && w < key[v]) {
                key[v] = w; parent[v] = u;
                pq.insert({w, v});
            }
        }
    }
    return mst;
}
