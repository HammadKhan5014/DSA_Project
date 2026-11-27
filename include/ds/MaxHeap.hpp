#pragma once
#include "DynamicArray.hpp"
// MaxHeap<T> — array-based; T must support operator< and operator>
// insert: O(log n) | extract_max: O(log n) | peek: O(1) | build: O(n)
template<typename T>
class MaxHeap {
    DynamicArray<T> arr_;
    int par(int i) { return (i-1)/2; }
    int lc(int i)  { return 2*i+1; }
    int rc(int i)  { return 2*i+2; }
    void swap_(int a, int b) { T t=arr_[a]; arr_[a]=arr_[b]; arr_[b]=t; }

    void sift_up(int i) {
        while (i > 0 && arr_[par(i)] < arr_[i]) { swap_(i, par(i)); i = par(i); }
    }
    void sift_down(int i) {
        int n = arr_.size();
        while (true) {
            int lg = i, l = lc(i), r = rc(i);
            if (l < n && arr_[l] > arr_[lg]) lg = l;
            if (r < n && arr_[r] > arr_[lg]) lg = r;
            if (lg == i) break;
            swap_(i, lg); i = lg;
        }
    }
public:
    void insert(const T& v) { arr_.push_back(v); sift_up(arr_.size()-1); }
    T extract_max() {
        T top = arr_[0]; arr_[0] = arr_.back(); arr_.pop_back();
        if (!arr_.empty()) sift_down(0);
        return top;
    }
    const T& peek() const { return arr_[0]; }
    bool empty() const { return arr_.empty(); }
    int  size()  const { return arr_.size(); }
    void clear()       { arr_.clear(); }
    void build(const DynamicArray<T>& src) {
        arr_ = src;
        for (int i = arr_.size()/2-1; i >= 0; --i) sift_down(i);
    }
};
