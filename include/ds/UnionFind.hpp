#pragma once
#include "DynamicArray.hpp"
// UnionFind (Disjoint Set Union) with path compression + union by rank
// find: O(α(n)) amortised | unite: O(α(n))
class UnionFind {
    DynamicArray<int> parent_, rank_;
    int components_;
public:
    explicit UnionFind(int n) : components_(n) {
        parent_.resize(n, 0);
        rank_.resize(n, 0);
        for (int i = 0; i < n; ++i) parent_[i] = i;
    }
    int find(int x) {
        if (parent_[x] != x) parent_[x] = find(parent_[x]); // path compression
        return parent_[x];
    }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (rank_[a] < rank_[b]) { int t=a; a=b; b=t; }
        parent_[b] = a;
        if (rank_[a] == rank_[b]) ++rank_[a];
        --components_;
        return true;
    }
    bool connected(int a, int b) { return find(a) == find(b); }
    int  components() const { return components_; }
};
