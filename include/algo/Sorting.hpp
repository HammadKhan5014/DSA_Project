#pragma once
#include "../ds/DynamicArray.hpp"
#include <chrono>
#include <iostream>
#include <iomanip>
#include <string>
#include <functional>

// ── Bubble Sort ── O(n²) — stable, in-place
template<typename T, typename Less = std::less<T>>
void bubble_sort(DynamicArray<T>& a, Less less = Less{}) {
    int n = a.size();
    for (int i = 0; i < n-1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n-1-i; ++j) {
            if (less(a[j+1], a[j])) { T t=a[j]; a[j]=a[j+1]; a[j+1]=t; swapped=true; }
        }
        if (!swapped) break;
    }
}

// ── Selection Sort ── O(n²) — unstable, in-place
template<typename T, typename Less = std::less<T>>
void selection_sort(DynamicArray<T>& a, Less less = Less{}) {
    int n = a.size();
    for (int i = 0; i < n-1; ++i) {
        int min_idx = i;
        for (int j = i+1; j < n; ++j)
            if (less(a[j], a[min_idx])) min_idx = j;
        if (min_idx != i) { T t=a[i]; a[i]=a[min_idx]; a[min_idx]=t; }
    }
}

// ── Insertion Sort ── O(n²) — stable, in-place
template<typename T, typename Less = std::less<T>>
void insertion_sort(DynamicArray<T>& a, int lo, int hi, Less less = Less{}) {
    for (int i = lo+1; i <= hi; ++i) {
        T key = a[i]; int j = i-1;
        while (j >= lo && less(key, a[j])) { a[j+1] = a[j]; --j; }
        a[j+1] = key;
    }
}
template<typename T, typename Less = std::less<T>>
void insertion_sort(DynamicArray<T>& a, Less less = Less{}) {
    if (!a.empty()) insertion_sort(a, 0, a.size()-1, less);
}

// ── Merge Sort ── O(n log n) — stable, recursive
template<typename T, typename Less = std::less<T>>
void merge_sort(DynamicArray<T>& a, int lo, int hi, Less less = Less{}) {
    if (lo >= hi) return;
    int mid = lo + (hi-lo)/2;
    merge_sort(a, lo,   mid, less);
    merge_sort(a, mid+1, hi, less);
    DynamicArray<T> tmp;
    int l = lo, r = mid+1;
    while (l <= mid && r <= hi) {
        if (!less(a[r], a[l])) tmp.push_back(a[l++]);
        else                    tmp.push_back(a[r++]);
    }
    while (l <= mid) tmp.push_back(a[l++]);
    while (r <= hi)  tmp.push_back(a[r++]);
    for (int i = lo; i <= hi; ++i) a[i] = tmp[i-lo];
}
template<typename T, typename Less = std::less<T>>
void merge_sort(DynamicArray<T>& a, Less less = Less{}) {
    if (!a.empty()) merge_sort(a, 0, a.size()-1, less);
}

// ── Quick Sort ── O(n log n) avg, O(n²) worst — median-of-three pivot
template<typename T, typename Less = std::less<T>>
static int qs_partition(DynamicArray<T>& a, int lo, int hi, Less& less) {
    int mid = lo + (hi-lo)/2;
    // median-of-three: sort lo, mid, hi then use a[hi] as pivot
    if (less(a[mid], a[lo])) { T t=a[lo]; a[lo]=a[mid]; a[mid]=t; }
    if (less(a[hi],  a[lo])) { T t=a[lo]; a[lo]=a[hi];  a[hi]=t;  }
    if (less(a[mid], a[hi])) { T t=a[hi]; a[hi]=a[mid]; a[mid]=t; }
    T pivot = a[hi]; int i = lo-1;
    for (int j = lo; j < hi; ++j)
        if (!less(pivot, a[j])) { ++i; T t=a[i]; a[i]=a[j]; a[j]=t; }
    T t=a[i+1]; a[i+1]=a[hi]; a[hi]=t;
    return i+1;
}
template<typename T, typename Less = std::less<T>>
void quick_sort(DynamicArray<T>& a, int lo, int hi, Less less = Less{}) {
    if (lo >= hi) return;
    int p = qs_partition(a, lo, hi, less);
    quick_sort(a, lo, p-1, less);
    quick_sort(a, p+1, hi, less);
}
template<typename T, typename Less = std::less<T>>
void quick_sort(DynamicArray<T>& a, Less less = Less{}) {
    if (!a.empty()) quick_sort(a, 0, a.size()-1, less);
}

// ── Heap Sort ── O(n log n) — in-place, not stable
template<typename T, typename Less = std::less<T>>
void heap_sort(DynamicArray<T>& a, Less less = Less{}) {
    int n = a.size();
    if (n <= 1) return;
    // Build max-heap
    std::function<void(int,int)> sift = [&](int i, int end) {
        while (true) {
            int lg = i, l = 2*i+1, r = 2*i+2;
            if (l <= end && less(a[lg], a[l])) lg = l;
            if (r <= end && less(a[lg], a[r])) lg = r;
            if (lg == i) break;
            T t=a[i]; a[i]=a[lg]; a[lg]=t; i = lg;
        }
    };
    for (int i = n/2-1; i >= 0; --i) sift(i, n-1);
    for (int end = n-1; end > 0; --end) {
        T t=a[0]; a[0]=a[end]; a[end]=t;
        sift(0, end-1);
    }
}

// ── Benchmark ──────────────────────────────────────────────────────────────
// Times all 4 sorts on random, sorted, and reverse-sorted input.
// Prints a formatted table. Uses std::vector internally (benchmark harness only).
#include <vector>
#include <cstdlib>
inline void benchmark_sorting() {
    using ms = std::chrono::duration<double, std::milli>;
    auto now = []{ return std::chrono::high_resolution_clock::now(); };

    std::cout << "\n=== Sorting Benchmark ===\n";
    std::cout << std::left
              << std::setw(12) << "Algorithm"
              << std::setw(10) << "N"
              << std::setw(14) << "Random(ms)"
              << std::setw(14) << "Sorted(ms)"
              << std::setw(16) << "Reverse(ms)" << "\n";
    std::cout << std::string(66, '-') << "\n";

    std::vector<int> sizes = {1000, 10000, 100000};
    std::vector<std::string> names = {"Bubble","Selection","Insertion","Merge","Quick","Heap"};

    for (int N : sizes) {
        std::vector<double> base(N);
        for (int i = 0; i < N; ++i) base[i] = (double)rand() / RAND_MAX;
        std::vector<double> sorted_base = base;
        std::sort(sorted_base.begin(), sorted_base.end());
        std::vector<double> rev_base = sorted_base;
        std::reverse(rev_base.begin(), rev_base.end());

        // Skip O(n²) sorts for large N (too slow)
        int start_algo = (N > 10000) ? 3 : 0;

        for (int ai = 0; ai < 6; ++ai) {
            if (ai < start_algo) continue;
            double t_rand = 0, t_sort = 0, t_rev = 0;

            auto run = [&](const std::vector<double>& src) -> double {
                DynamicArray<double> arr;
                for (double v : src) arr.push_back(v);
                auto s = now();
                if      (ai == 0) bubble_sort(arr);
                else if (ai == 1) selection_sort(arr);
                else if (ai == 2) insertion_sort(arr);
                else if (ai == 3) merge_sort(arr);
                else if (ai == 4) quick_sort(arr);
                else              heap_sort(arr);
                return std::chrono::duration_cast<ms>(now()-s).count();
            };

            t_rand = run(base);
            t_sort = run(sorted_base);
            t_rev  = run(rev_base);

            std::cout << std::left
                      << std::setw(12) << names[ai]
                      << std::setw(10) << N
                      << std::setw(14) << std::fixed << std::setprecision(3) << t_rand
                      << std::setw(14) << t_sort
                      << std::setw(16) << t_rev << "\n";
        }
    }
}
