# Quantitative Stock Portfolio & Risk Analyzer

**Course:** CS2003 — Data Structures & Business Applications  
**Institute:** FAST-NUCES Islamabad | Fall 2026  
**Deadline:** 29 November 2026 · **Demo:** 30 Nov – 4 Dec 2026

---

## Project Description

A console-based quantitative finance tool that demonstrates every major data structure and algorithm from the CS2003 syllabus in a realistic domain — stock portfolio management and risk analysis.

---

## Architecture Overview

```
src/main.cpp  ──► io/CSVLoader ──► data/*.csv
                   │
                   ▼
            core/Stock (DynamicArray<double>)
                   │
        core/Portfolio
          ├── AVLTree (holdings)
          ├── DoublyLinkedList (transaction history)
          ├── Stack (undo/redo)
          └── CircularQueue (order queue + SMA)
                   │
        core/RiskEngine ──► algo/Sorting (VaR sort)
                   │
            ds/Graph ◄── correlation matrix
                   │
         algo/GraphAlgo
           ├── BFS / DFS  (clusters)
           ├── Kruskal + Prim (MST)
           └── Dijkstra (shock path)
                   │
       algo/Backtracking (portfolio optimiser)
```

---

## Features

| # | Menu Option | Data Structures / Algorithms Used |
|---|-------------|----------------------------------|
| 1 | Load market data | CSVLoader, DynamicArray, AVLTree index |
| 2 | View stock / search | AVLTree lookup, binary search on dates, CircularQueue SMA |
| 3 | Buy / Sell (queued) | CircularQueue (order queue), AVLTree (holdings) |
| 4 | Undo / Redo | Stack (undo/redo), DoublyLinkedList (history) |
| 5 | Portfolio summary | DoublyLinkedList forward/backward traversal |
| 6 | Risk report | Merge sort (VaR), mean, vol, Sharpe, beta, CVaR, drawdown |
| 7 | Top-K rankings | MaxHeap / MinHeap |
| 8 | Correlation clusters | Graph (adj-list), BFS, DFS |
| 9 | Market MST | Kruskal (UnionFind), Prim (MinHeap), chrono timing |
| 10 | Shock path | Dijkstra (MinHeap), path reconstruction |
| 11 | Portfolio optimiser | Recursive backtracking |
| 12 | Benchmarks | All 4 sorts + linear/binary search with chrono |
| 13 | BST vs AVL demo | BST (degenerates) vs AVLTree (balanced) |

---

## Course Topic Coverage

| Topic | File | Feature |
|-------|------|---------|
| Dynamic Array | `include/ds/DynamicArray.hpp` | Price/return series; O(1) amortised push |
| Doubly Linked List | `include/ds/DoublyLinkedList.hpp` | Transaction history |
| Stack | `include/ds/Stack.hpp` | Undo/redo |
| Circular Queue | `include/ds/CircularQueue.hpp` | Order queue + 20-day SMA window |
| BST | `include/ds/BST.hpp` | Ticker lookup; demo of degeneration |
| AVL Tree | `include/ds/AVLTree.hpp` | Balanced ticker lookup |
| Max/Min Heap | `include/ds/MaxHeap.hpp`, `MinHeap.hpp` | Top-K; inside Prim & Dijkstra |
| BFS / DFS | `include/algo/GraphAlgo.hpp` | Correlation clusters |
| Dijkstra | `include/algo/GraphAlgo.hpp` | Shock propagation path |
| Kruskal + Prim | `include/algo/GraphAlgo.hpp` | Mantegna correlation MST |
| Bubble Sort | `include/algo/Sorting.hpp` | Benchmarks (O(n²), stable, early-exit) |
| Selection Sort | `include/algo/Sorting.hpp` | Benchmarks (O(n²), in-place) |
| Insertion Sort | `include/algo/Sorting.hpp` | Benchmarks (O(n²), stable) |
| Merge Sort | `include/algo/Sorting.hpp` | Returns sorted for VaR (recursive, O(n log n)) |
| Quick Sort | `include/algo/Sorting.hpp` | Benchmarks (median-of-three pivot, O(n log n) avg) |
| Heap Sort | `include/algo/Sorting.hpp` | Benchmarks (O(n log n), in-place) |
| Binary Search | `include/algo/Searching.hpp` | Date lookup in price series |
| Recursive Backtracking | `include/algo/Backtracking.hpp` | Portfolio optimiser |

**Topics not implemented:**
- **B-Tree:** AVL is optimal for in-memory key lookup; B-Trees are designed for disk I/O.
- **Bellman-Ford:** All correlation distances are non-negative, so Dijkstra is strictly superior.

---

## Complexity Table

| Structure / Algorithm | Key Operation | Complexity |
|-----------------------|---------------|-----------|
| DynamicArray | push_back | O(1) amortised |
| DoublyLinkedList | insert front/back | O(1) |
| Stack | push / pop | O(1) |
| CircularQueue | enqueue / dequeue | O(1) |
| BST | insert / search | O(h) = O(n) worst |
| AVL Tree | insert / search | O(log n) guaranteed |
| Max/Min Heap | insert / extract | O(log n) |
| BFS / DFS | traversal | O(V + E) |
| Dijkstra | shortest path | O((V+E) log V) |
| Kruskal | MST | O(E log E) |
| Prim | MST | O((V+E) log V) |
| Bubble / Selection / Insertion Sort | sort | O(n²) |
| Merge / Quick / Heap Sort | sort | O(n log n) |
| Binary Search | search | O(log n) |
| Backtracking Optimiser | optimise | O(2^n) worst |

---

## Build & Run

> **All code is header-only. Run with a single `g++` command — no CMake needed.**

```powershell
# 1. Generate synthetic data (once)
python tools/generate_data.py

# 2. Compile (single command)
g++ -std=c++17 -Iinclude src/main.cpp -o analyzer.exe

# 3. Run
.\analyzer.exe
```

**Requires:** g++ 13+ with C++17 support. On Windows, install [MSYS2](https://www.msys2.org/) and run:
```
pacman -S mingw-w64-ucrt-x86_64-gcc
```
Then add `C:\msys64\ucrt64\bin` to your PATH.

**Alternative one-liner (if g++ is not in PATH):**
```powershell
& "C:\msys64\ucrt64\bin\g++.exe" -std=c++17 -Iinclude src/main.cpp -o analyzer.exe
.\analyzer.exe
```

---

## Group Members

| # | Name | GitHub | Modules |
|---|------|--------|---------|
| 1 | Sardar Hammad Khan | HammadKhan5014 | Integration, Graph DS+algos, CMake, CSVLoader |
| 2 | Manal Fida | manalfida111 | Linear DS, Stock, Transaction |
| 3 | Muhammad Waqar | waqarsamaking | BST, AVLTree, MaxHeap, MinHeap |
| 4 | Uzair Baig | UzairBaiig | Sorting, Searching, Benchmarks, RiskEngine, Backtracking |