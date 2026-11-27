#pragma once
#include "DynamicArray.hpp"
#include <string>

struct Edge { int to; double weight; };

// Adjacency-list weighted undirected graph
// add_node: O(1) | add_edge: O(1) | neighbors: O(1) access
class Graph {
    DynamicArray<DynamicArray<Edge>> adj_;
    DynamicArray<std::string>        labels_;
    int n_ = 0;
public:
    // Returns the new node's index
    int add_node(const std::string& label = "") {
        adj_.push_back(DynamicArray<Edge>());
        labels_.push_back(label);
        return n_++;
    }
    void add_edge(int u, int v, double w) {
        adj_[u].push_back({v, w});
        adj_[v].push_back({u, w});
    }
    // Directed edge (used internally by some algorithms)
    void add_directed_edge(int u, int v, double w) {
        adj_[u].push_back({v, w});
    }
    const DynamicArray<Edge>& neighbors(int u) const { return adj_[u]; }
    int   num_nodes() const { return n_; }
    const std::string& label(int u) const { return labels_[u]; }
    void  clear() { adj_.clear(); labels_.clear(); n_ = 0; }
};
