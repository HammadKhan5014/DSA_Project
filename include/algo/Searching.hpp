#pragma once
#include "../ds/DynamicArray.hpp"
#include <string>
#include <chrono>
#include <iostream>
#include <iomanip>

// Linear search — O(n) — returns index or -1
template<typename T>
int linear_search(const DynamicArray<T>& a, const T& target) {
    for (int i = 0; i < a.size(); ++i)
        if (a[i] == target) return i;
    return -1;
}

// Binary search — O(log n) — array must be sorted; returns index or -1
template<typename T>
int binary_search(const DynamicArray<T>& a, const T& target) {
    int lo = 0, hi = a.size()-1;
    while (lo <= hi) {
        int mid = lo + (hi-lo)/2;
        if      (a[mid] == target) return mid;
        else if (a[mid]  < target) lo = mid+1;
        else                       hi = mid-1;
    }
    return -1;
}

// Binary search for nearest date in a sorted date array
// Returns the index of the nearest date (by string comparison — YYYY-MM-DD sorts correctly)
inline int binary_search_nearest_date(const DynamicArray<std::string>& dates,
                                       const std::string& target) {
    if (dates.empty()) return -1;
    int lo = 0, hi = dates.size()-1, best = 0;
    while (lo <= hi) {
        int mid = lo + (hi-lo)/2;
        if (dates[mid] == target) return mid;
        if (dates[mid] < target) { best = mid; lo = mid+1; }
        else                     hi = mid-1;
    }
    return best;
}

// Demo: compare linear vs binary search on a sorted array of doubles
inline void benchmark_search(int N = 100000) {
    using us = std::chrono::duration<double, std::micro>;
    DynamicArray<double> arr(N, 0.0);
    for (int i = 0; i < N; ++i) arr[i] = (double)i;

    double target = N * 0.75;

    auto t0 = std::chrono::high_resolution_clock::now();
    int r1 = linear_search(arr, target);
    auto t1 = std::chrono::high_resolution_clock::now();
    int r2 = binary_search(arr, target);
    auto t2 = std::chrono::high_resolution_clock::now();

    double lin = std::chrono::duration_cast<us>(t1-t0).count();
    double bin = std::chrono::duration_cast<us>(t2-t1).count();

    std::cout << "\n=== Search Benchmark (N=" << N << ", target=" << target << ") ===\n";
    std::cout << "Linear search : " << std::fixed << std::setprecision(2) << lin << " µs  (found at index " << r1 << ")\n";
    std::cout << "Binary search : " << bin << " µs  (found at index " << r2 << ")\n";
    std::cout << "Speedup       : " << lin/bin << "x\n";
}
