# PLAN.md — Quantitative Stock Portfolio & Risk Analyzer

**Course:** CS2003 — Data Structures & Business Applications  
**Deadline:** 29 November 2026 · **Demos:** 30 Nov – 4 Dec 2026  
**Today:** 27 November 2026 (≈ 2 days of work)

---

## Team

| # | Name | GitHub | Email | OS |
|---|------|--------|-------|----|
| 1 | Sardar Hammad Khan (repo owner) | HammadKhan5014 | i245014@isb.nu.edu.pk | Windows 11 |
| 2 | Manal Fida | manalfida111 | manalfida01@gmail.com | Windows 11 |
| 3 | Muhammad Waqar | `<<TBD>>` | `<<TBD>>` | Windows 11 |
| 4 | Uzair Baig | UzairBaiig | uzair276h@gmail.com | Windows 11 |

> **Action (Hammad):** once Waqar's GitHub username and email are known, update this table, run `git add PLAN.md && git commit -m "docs: add Waqar's details"` on `main`, and add him as a collaborator on GitHub.

---

## 1. Architecture Overview

### 1.1 Directory Tree

```
quant-portfolio-risk-analyzer/
├── CMakeLists.txt
├── README.md
├── PLAN.md
│
├── include/
│   ├── ds/                    # Hand-written data structures
│   │   ├── DynamicArray.hpp
│   │   ├── DoublyLinkedList.hpp
│   │   ├── Stack.hpp
│   │   ├── CircularQueue.hpp
│   │   ├── BST.hpp
│   │   ├── AVLTree.hpp
│   │   ├── MaxHeap.hpp
│   │   ├── MinHeap.hpp
│   │   ├── Graph.hpp          # Adjacency-list graph
│   │   └── UnionFind.hpp      # For Kruskal's MST
│   │
│   ├── algo/                  # Algorithm implementations
│   │   ├── Sorting.hpp        # Insertion/merge/quick/heap sort + benchmark
│   │   ├── Searching.hpp      # Linear search & binary search
│   │   ├── GraphAlgo.hpp      # BFS, DFS, Dijkstra, Kruskal, Prim
│   │   └── Backtracking.hpp   # Portfolio optimiser
│   │
│   ├── core/                  # Domain models
│   │   ├── Stock.hpp          # Ticker, price series, return series
│   │   ├── Portfolio.hpp      # Holdings, budget, weights
│   │   ├── Transaction.hpp    # Buy/sell record (stored in DoublyLinkedList)
│   │   └── RiskEngine.hpp     # All quant metrics
│   │
│   └── io/
│       ├── CSVLoader.hpp      # Reads data/ CSVs into DynamicArray
│       └── PortfolioIO.hpp    # Save/load portfolio to plain text file
│
├── src/
│   ├── core/
│   │   ├── Stock.cpp
│   │   ├── Portfolio.cpp
│   │   ├── RiskEngine.cpp
│   │   └── PortfolioIO.cpp
│   ├── io/
│   │   └── CSVLoader.cpp
│   └── main.cpp               # Menu loop, owned by Hammad
│
├── data/                      # One CSV per ticker (generated or real)
│   └── .gitkeep
│
├── tools/
│   └── generate_data.py       # Synthetic data generator (GBM + sector shocks)
│
├── tests/
│   ├── TestRunner.hpp         # ~50-line self-written assert macro + runner
│   ├── test_ds.cpp            # Tests for all data structures
│   ├── test_algo.cpp          # Tests for sorting, searching, graph algos
│   └── test_risk.cpp          # Tests for RiskEngine metrics
│
└── docs/
    └── viva/
        ├── hammad.md
        ├── manal.md
        ├── waqar.md
        └── uzair.md
```

### 1.2 Module Dependency Diagram (ASCII)

```
main.cpp
  ├── io/CSVLoader  ──────────────────► data/*.csv
  │       │
  │       ▼
  │   core/Stock  ◄──── ds/DynamicArray<double>
  │       │
  ├── core/Portfolio ◄── ds/DoublyLinkedList<Transaction>
  │       │            ◄── ds/Stack<PortfolioAction>  (undo/redo)
  │       │            ◄── ds/CircularQueue<Order>    (pending orders + SMA)
  │       │
  ├── core/RiskEngine ◄── algo/Sorting  (sort returns for VaR)
  │       │            ◄── algo/Searching (binary search on dates)
  │       │
  ├── ds/BST / ds/AVLTree  ◄── string ticker keys
  ├── ds/MaxHeap / ds/MinHeap ◄── top-K rankings, price alerts
  │
  ├── ds/Graph ◄── RiskEngine (correlation matrix → edge weights)
  │       │
  │       ▼
  │   algo/GraphAlgo
  │       ├── BFS / DFS      (correlation clusters)
  │       ├── Kruskal  ◄── ds/UnionFind
  │       ├── Prim     ◄── ds/MinHeap
  │       └── Dijkstra ◄── ds/MinHeap
  │
  ├── algo/Backtracking  ◄── core/Portfolio (optimiser)
  └── io/PortfolioIO
```

### 1.3 Class Responsibilities (brief)

| Class | File | Responsibility |
|-------|------|----------------|
| `DynamicArray<T>` | ds/DynamicArray.hpp | Resizable array, doubling strategy; holds price/return series |
| `DoublyLinkedList<T>` | ds/DoublyLinkedList.hpp | Transaction history; O(1) push_front/push_back, bidirectional traversal |
| `Stack<T>` | ds/Stack.hpp | Undo/redo stack backed by DynamicArray |
| `CircularQueue<T>` | ds/CircularQueue.hpp | FIFO order queue; also computes sliding-window SMA |
| `BST<K,V>` | ds/BST.hpp | Ticker → stock index; demonstrates degeneration on sorted input |
| `AVLTree<K,V>` | ds/AVLTree.hpp | Self-balancing ticker tree; prints height after each insert |
| `MaxHeap<T>` / `MinHeap<T>` | ds/MaxHeap.hpp / MinHeap.hpp | Top-K gainers/losers; price alerts; used inside Prim & Dijkstra |
| `Graph` | ds/Graph.hpp | Adjacency-list weighted undirected graph for correlation network |
| `UnionFind` | ds/UnionFind.hpp | DSU for Kruskal |
| `Sorting` | algo/Sorting.hpp | Insertion/merge/quick/heap sort + chrono benchmark table |
| `Searching` | algo/Searching.hpp | Linear & binary search on date-indexed price series |
| `GraphAlgo` | algo/GraphAlgo.hpp | BFS, DFS, Dijkstra, Kruskal, Prim — all as free functions |
| `Backtracking` | algo/Backtracking.hpp | Recursive portfolio optimiser with memoisation |
| `Stock` | core/Stock.hpp | Ticker string, DynamicArray of OHLCV, computed log-return series |
| `Portfolio` | core/Portfolio.hpp | Holdings map (AVLTree), budget, pending orders queue |
| `RiskEngine` | core/RiskEngine.hpp | All quant metrics (Sharpe, VaR, beta, drawdown, correlation) |
| `CSVLoader` | io/CSVLoader.hpp | Parses CSV → Stock objects; validates header; handles CRLF |
| `PortfolioIO` | io/PortfolioIO.hpp | Save/load holdings + transaction history to plain-text file |

---

## 2. Environment Setup (Windows 11 for all members)

### 2.1 Compiler — MSYS2 / MinGW-w64

```powershell
# 1. Download and run the MSYS2 installer from https://www.msys2.org/
#    Install to C:\msys64  (default)

# 2. Open "MSYS2 MSYS" terminal and run:
pacman -Syu                                # update package database
pacman -S mingw-w64-ucrt-x86_64-gcc \
          mingw-w64-ucrt-x86_64-cmake \
          mingw-w64-ucrt-x86_64-ninja \
          git

# 3. Add to Windows PATH (System → Advanced → Environment Variables):
#    C:\msys64\ucrt64\bin
#    C:\msys64\usr\bin

# 4. Open a new PowerShell / cmd and verify:
g++ --version        # should print g++ 13.x or 14.x
cmake --version      # should print cmake 3.28.x or similar
git --version        # should print git 2.x
```

> **Alternative (no MSYS2):** Install **Visual Studio 2022 Community** (free), tick "Desktop development with C++". This gives `cl.exe` + CMake + Ninja. CMake steps stay the same but swap `g++` for `cl`.

> **Python for data generator:** Python 3.10+ (from python.org or `winget install Python.Python.3`). Needed only once to generate CSV files.

### 2.2 Git Configuration (each member does this once)

```powershell
git config --global user.name  "Your Full Name"
git config --global user.email "your@email.com"
git config --global core.autocrlf true    # Windows: convert CRLF on checkout, LF on commit
```

Replace name/email with the values from the team table above.

### 2.3 GitHub Authentication

Option A — GitHub CLI (recommended):
```powershell
winget install --id GitHub.cli
gh auth login       # follow prompts, choose HTTPS, browser
```

Option B — Personal Access Token:
GitHub → Settings → Developer Settings → Personal Access Tokens → Fine-grained token → tick "Contents: read & write" on the repo. Use the token as the password when `git push` prompts for credentials.

### 2.4 VS Code Extensions (optional but recommended)

- C/C++ (ms-vscode.cpptools)
- CMake Tools (ms-vscode.cmake-tools)
- GitLens

---

## 3. GitHub Setup and Workflow

### 3.1 Hammad Creates the Repository (once)

**Via web UI:**
1. Go to github.com → New repository
2. Name: `quant-portfolio-risk-analyzer`
3. Visibility: **Public**
4. Add `.gitignore`: template **C++**
5. Add licence: **MIT**
6. Create repository

Then clone and add `PLAN.md` + skeleton `README.md`:
```powershell
git clone https://github.com/HammadKhan5014/quant-portfolio-risk-analyzer.git
cd quant-portfolio-risk-analyzer
# copy PLAN.md here
git add PLAN.md README.md
git commit -m "docs: initial PLAN and README skeleton"
git push origin main
```

**Via GitHub CLI (alternative):**
```powershell
gh repo create quant-portfolio-risk-analyzer --public --clone \
  --gitignore C++ --license MIT --description "CS2003 Capstone"
```

### 3.2 Add Collaborators (Hammad does this)

GitHub → repo → Settings → Collaborators → Add people:
- `manalfida111`
- `<<Waqar's username>>`
- `UzairBaiig`

Each member will receive an email invite; they must accept it before they can push.

### 3.3 Each Member: First-Time Clone

```powershell
git clone https://github.com/HammadKhan5014/quant-portfolio-risk-analyzer.git
cd quant-portfolio-risk-analyzer
git config user.name  "Your Name"
git config user.email "your@email.com"
```

### 3.4 Branching Model

```
main          ← protected; only merge via PR after review
  └── dev     ← integration branch; members merge their features here first
        ├── feature/hammad-core         (integration, menu, graph, CMake)
        ├── feature/manal-linear        (DynamicArray, List, Stack, Queue)
        ├── feature/waqar-hierarchical  (BST, AVL, Heap)
        └── feature/uzair-algo          (Sorting, Searching, RiskEngine, Backtracking)
```

**Daily workflow for each member:**

```powershell
# Start work
git checkout dev
git pull origin dev
git checkout -b feature/<your-name>-<module>

# ... write code ...

git add include/ds/DynamicArray.hpp src/ds/DynamicArray.cpp
git commit -m "feat(ds): implement DynamicArray with doubling strategy"

git push origin feature/<your-name>-<module>

# Open a PR on GitHub: base = dev, compare = your branch
# Request review from one teammate
# After approval and no conflicts → merge via GitHub UI (Squash or Merge commit, your choice)
```

**Commit message convention:**
```
<type>(<scope>): <short description>

Types:  feat | fix | docs | test | refactor | perf | chore
Scopes: ds | algo | core | io | tools | tests | docs

Examples:
  feat(ds): add AVLTree with left/right rotations
  fix(algo): handle negative weights in Dijkstra early-exit
  test(ds): add edge-case tests for empty CircularQueue
  docs(viva): add Hammad's viva prep notes
```

**Resolving a merge conflict (worked example):**
```powershell
# You are on feature/manal-linear and dev has moved on
git fetch origin
git merge origin/dev             # conflict appears in, say, CMakeLists.txt

# Open CMakeLists.txt, look for <<<<<<< HEAD ... ======= ... >>>>>>> origin/dev
# Keep both changes by hand, delete the conflict markers
# Then:
git add CMakeLists.txt
git commit -m "chore: resolve merge conflict in CMakeLists.txt"
git push origin feature/manal-linear
```

**Protected `main`:** Hammad enables branch protection in GitHub Settings → Branches → Add rule → `main` → Require pull request before merging. Once `dev` is stable and all tests pass, open one final PR from `dev` → `main`.

---

## 4. Work Breakdown & Ownership

> Rule: each member owns at least one data structure and one algorithm. They must commit their files from their own account.

### 4-Member Split

| Module | Owner | Files |
|--------|-------|-------|
| **Integration, menu, CMake, CSVLoader** | **Hammad** | `src/main.cpp`, `io/CSVLoader.*`, `CMakeLists.txt` |
| **Graph DS + all graph algorithms** | **Hammad** | `ds/Graph.hpp`, `ds/UnionFind.hpp`, `algo/GraphAlgo.hpp` |
| **DynamicArray, DoublyLinkedList, Stack, CircularQueue** | **Manal** | `ds/DynamicArray.hpp`, `ds/DoublyLinkedList.hpp`, `ds/Stack.hpp`, `ds/CircularQueue.hpp` |
| **Stock & Transaction domain models** | **Manal** | `core/Stock.*`, `core/Transaction.hpp`, `core/PortfolioIO.*` |
| **BST, AVLTree** | **Waqar** | `ds/BST.hpp`, `ds/AVLTree.hpp` |
| **MaxHeap, MinHeap** | **Waqar** | `ds/MaxHeap.hpp`, `ds/MinHeap.hpp` |
| **Sorting (all 4) + Searching + Benchmarks** | **Uzair** | `algo/Sorting.hpp`, `algo/Searching.hpp` |
| **RiskEngine + Backtracking optimiser** | **Uzair** | `core/RiskEngine.*`, `algo/Backtracking.hpp` |
| **Data generator** | **Hammad** | `tools/generate_data.py` |
| **Test runner + all tests** | **Shared** | `tests/TestRunner.hpp`, `tests/test_*.cpp` — each member writes tests for their own modules |
| **Viva docs** | **Each member** | `docs/viva/<name>.md` |
| **README.md** | **Hammad** (with input from all) | `README.md` |

### 3-Member Fallback (if Waqar cannot contribute)

| Module | Owner |
|--------|-------|
| DynamicArray, DoublyLinkedList, Stack, CircularQueue, Stock, Transaction | **Manal** |
| BST, AVLTree, MaxHeap, MinHeap | **Manal** (simpler heap only) or **Uzair** takes heap |
| Sorting, Searching, Benchmarks, RiskEngine, Backtracking | **Uzair** |
| Graph DS + graph algos, Integration, Menu, CSVLoader, CMake, data generator | **Hammad** |

---

## 5. Phased Timeline

### Phase 0 — Environment & Repo (Target: Nov 27, morning)

- [ ] Hammad: create repo, push `PLAN.md` and skeleton `README.md`
- [ ] Hammad: add collaborators
- [ ] All members: install MSYS2 + g++ + CMake + Git, verify versions
- [ ] All members: clone repo, configure git user.name/email, authenticate
- [ ] Hammad: add minimal `CMakeLists.txt` (see Section 6) with a "hello world" `main.cpp`
- [ ] All members: `cmake -S . -B build && cmake --build build && .\build\analyzer.exe`
- [ ] **Checkpoint:** every member has a green build on their machine

### Phase 1 — Core Structures & First Run (Target: Nov 27, afternoon)

- [ ] Manal: implement `DynamicArray<T>` with push_back, operator[], resize, destructor
- [ ] Hammad: implement `CSVLoader` (read one CSV, populate a `Stock` with a `DynamicArray<double>` of Close prices)
- [ ] Hammad: write `tools/generate_data.py` (see Section 6.3) and commit generated CSVs to `data/`
- [ ] Hammad: wire `main.cpp` to load all CSVs and print ticker + number of data points for each stock
- [ ] **Checkpoint:** `.\build\analyzer.exe` loads data and prints e.g. `AAPL: 500 days loaded`

### Phase 2 — Parallel Module Development (Target: Nov 27 evening – Nov 28 morning)

Each member works on their own branch simultaneously.

**Manal (feature/manal-linear):**
- `DoublyLinkedList<Transaction>`: insert_front, insert_back, remove, print_forward, print_backward
- `Stack<PortfolioAction>`: push, pop, peek, is_empty (backed by DynamicArray)
- `CircularQueue<T>`: fixed-capacity enqueue/dequeue + `compute_sma()` helper
- `Stock` and `Transaction` classes with all fields
- Unit tests for all four structures

**Waqar (feature/waqar-hierarchical):**
- `BST<std::string, int>`: insert, search, in-order traversal, height
- `AVLTree<std::string, int>`: insert with rotations, search, height; print height after each insert
- `MaxHeap<T>` / `MinHeap<T>`: array-based, insert, extract_max/min, heapify
- BST vs AVL demo function: insert 20 tickers in sorted order, print heights
- Unit tests for all four structures

**Uzair (feature/uzair-algo):**
- `Sorting.hpp`: `insertion_sort`, `merge_sort`, `quick_sort`, `heap_sort` (all templated, comparison-function parameter)
- `Searching.hpp`: `linear_search` and `binary_search` on date strings or index
- `Benchmarks`: `benchmark_sorting()` function that times each sort on 1k/10k/100k random, sorted, reverse-sorted input using `<chrono>` and prints a formatted table
- `RiskEngine`: daily log returns, mean, volatility, Sharpe, beta, correlation matrix, Historical VaR 95%/99%, CVaR, max drawdown
- `Backtracking`: recursive optimiser — tries all subsets of stocks within budget and risk cap, returns the best portfolio; add memoisation map keyed on (remaining budget, stock index)
- Unit tests for sorting correctness, searching, and at least 3 risk metrics

**Hammad (feature/hammad-core):**
- `Graph` adjacency-list: add_node, add_edge, get_neighbors, edge_weight
- `UnionFind`: make_set, find (with path compression), union_by_rank
- `GraphAlgo`: BFS, DFS (both return visited-node list), Dijkstra (returns distance map + previous-node map), Kruskal (returns MST edge list), Prim (returns MST edge list using MinHeap)
- `Portfolio` class: AVLTree of holdings, `DoublyLinkedList<Transaction>` history, two `Stack`s for undo/redo, `CircularQueue` for pending orders
- Build the correlation graph from `RiskEngine`'s correlation matrix
- Menu skeleton (all options print "not implemented yet" except Load and Exit)

### Phase 3 — Integration & Full Menu (Target: Nov 28 afternoon)

- [ ] Merge all feature branches into `dev` (resolve conflicts in `CMakeLists.txt` and `main.cpp`)
- [ ] Hammad: wire each menu option to the real function
- [ ] All members: run the full program, test each menu path
- [ ] Fix integration bugs
- [ ] **Checkpoint:** all 13 menu options work end-to-end without crashing

### Phase 4 — Polish, Submission (Target: Nov 28 evening – Nov 29)

- [ ] Uzair / All: run benchmark mode; verify the table prints cleanly
- [ ] Waqar: run BST vs AVL demo; verify heights are printed
- [ ] All: run tests (`.\build\tests`)
- [ ] All: write `docs/viva/<name>.md`
- [ ] Hammad: fill in `README.md` (see Section 8)
- [ ] Hammad: open PR `dev` → `main`, get one approval, merge
- [ ] Hammad: `git tag v1.0 && git push origin v1.0`
- [ ] Verify repo is public: open in private/incognito browser, confirm files are visible
- [ ] `git archive --format=zip --output=submission.zip v1.0`
- [ ] Submit zip + repo URL

---

## 6. First-Run Checklist

### 6.1 Minimal CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.16)
project(analyzer CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra)

# Optional: AddressSanitizer (comment out if it causes linker issues on MinGW)
# add_compile_options(-fsanitize=address)
# add_link_options(-fsanitize=address)

include_directories(include)

file(GLOB_RECURSE SRC_FILES src/*.cpp)
add_executable(analyzer ${SRC_FILES})

# Tests executable
file(GLOB_RECURSE TEST_FILES tests/*.cpp)
add_executable(run_tests ${TEST_FILES})
target_include_directories(run_tests PRIVATE include)
```

**Fallback one-liner (if CMake won't cooperate on a member's machine):**
```powershell
g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp src/core/*.cpp src/io/*.cpp -o analyzer.exe
```

### 6.2 Build & Run Commands

```powershell
# From the repo root:
python tools/generate_data.py        # generate data/*.csv (once)
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
.\build\analyzer.exe
```

### 6.3 Data Generator (`tools/generate_data.py`)

```python
"""
Synthetic daily OHLCV generator using Geometric Brownian Motion
with sector-correlated shocks. Writes one CSV per ticker to data/.
Format: Date,Open,High,Low,Close,Volume
"""
import random, math, os, csv
from datetime import date, timedelta

TICKERS = {
    "TECH": ["AAPL","MSFT","GOOGL","META","NVDA","TSLA"],
    "FIN":  ["JPM","GS","BAC","WFC","C"],
    "HLTH": ["JNJ","PFE","UNH","MRK","ABT"],
    "ENRG": ["XOM","CVX","COP","SLB"],
    "INDEX":["INDEX"],
}
ALL = [(t, s) for s, ts in TICKERS.items() for t in ts]
DAYS = 500
START = date(2023, 1, 2)
MU, SIGMA = 0.0003, 0.015        # daily drift and vol
SECTOR_SHOCK = 0.4               # fraction of vol from sector factor

os.makedirs("data", exist_ok=True)
random.seed(42)

sector_shocks = {s: 0.0 for s in TICKERS}
prices = {t: 50 + random.random() * 150 for t, _ in ALL}
dates = []
d = START
for _ in range(DAYS):
    while d.weekday() >= 5:
        d += timedelta(1)
    dates.append(d)
    d += timedelta(1)

rows = {t: [] for t, _ in ALL}
for dt in dates:
    for s in sector_shocks:
        sector_shocks[s] = random.gauss(0, SIGMA * SECTOR_SHOCK)
    for t, s in ALL:
        z = random.gauss(0, SIGMA * (1 - SECTOR_SHOCK)) + sector_shocks[s]
        ret = math.exp(MU + z)
        op = prices[t]
        cl = op * ret
        hi = max(op, cl) * (1 + abs(random.gauss(0, 0.003)))
        lo = min(op, cl) * (1 - abs(random.gauss(0, 0.003)))
        vol = int(random.uniform(1e6, 5e6))
        rows[t].append((dt.isoformat(), round(op,2), round(hi,2), round(lo,2), round(cl,2), vol))
        prices[t] = cl

for t, _ in ALL:
    with open(f"data/{t}.csv", "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["Date","Open","High","Low","Close","Volume"])
        w.writerows(rows[t])

print(f"Generated {len(ALL)} tickers × {DAYS} days in data/")
```

**Using real Yahoo Finance CSVs:**  
On Yahoo Finance, search a ticker → Historical Data → Download. The downloaded CSV has the same `Date,Open,High,Low,Close,Adj Close,Volume` format. Remove the `Adj Close` column (or update `CSVLoader` to skip column index 5) and place the file in `data/<TICKER>.csv`.

### 6.4 Expected First Output

```
Loaded 21 tickers.
  AAPL   : 500 days  [2023-01-02 .. 2024-12-19]
  MSFT   : 500 days  [2023-01-02 .. 2024-12-19]
  ...
  INDEX  : 500 days  [2023-01-02 .. 2024-12-19]

=== Quant Portfolio & Risk Analyzer ===
 1. Load market data
 2. View stock / search ticker
 ...
 0. Exit
Choice:
```

### 6.5 Common Errors & Fixes

| Error | Cause | Fix |
|-------|-------|-----|
| `cmake: command not found` | PATH not updated | Restart PowerShell after adding `C:\msys64\ucrt64\bin` |
| `CMake Error: could not find compiler` | Wrong generator | Use `-G "MinGW Makefiles"` or `-G "Ninja"` |
| `No such file or directory: data/AAPL.csv` | Generator not run | `python tools/generate_data.py` |
| CRLF in CSV causes parse errors | Windows line endings | `CSVLoader` strips `\r` with `line.erase(remove(line.begin(),line.end(),'\r'),line.end())` |
| `undefined reference to WinMain` | No `main()` found | Make sure `src/main.cpp` is included in `SRC_FILES` |
| ASan not found on MinGW | MinGW ASan limited | Comment out the two `fsanitize` lines in CMakeLists.txt; use Valgrind on WSL if needed |

---

## 7. Testing

### 7.1 TestRunner.hpp (self-written, ~40 lines)

```cpp
// tests/TestRunner.hpp
#pragma once
#include <iostream>
#include <string>

static int _pass = 0, _fail = 0;

#define ASSERT_EQ(a, b) do { \
    if ((a) == (b)) { ++_pass; } \
    else { ++_fail; \
      std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ \
                << "  expected " << (b) << " got " << (a) << "\n"; } \
} while(0)

#define ASSERT_TRUE(x) ASSERT_EQ(!!(x), true)
#define ASSERT_FALSE(x) ASSERT_EQ(!!(x), false)

inline void print_results() {
    std::cout << "\n=== Test results: " << _pass << " passed, "
              << _fail << " failed ===\n";
}
```

### 7.2 Key Test Cases (each member adds tests for their module)

**DynamicArray:** push 1000 items → check size/capacity; access index 999; pop all → check size 0; copy constructor produces independent copy.

**Stack:** push 5, peek, pop 5 → check underflow returns false; push/pop interleaved.

**CircularQueue:** fill to capacity, attempt enqueue → check overflow; dequeue all, attempt dequeue → check underflow; SMA after 20 enqueues matches manual calculation.

**BST/AVL:** insert sorted sequence 1..20 → BST height ≈ 20, AVL height ≈ 5; search present and absent key; delete root (if implemented).

**MaxHeap:** insert [3,1,4,1,5,9,2,6] → extract_max returns 9, then 6, then 5; heap property preserved after each extraction.

**Graph/GraphAlgo:** 5-node fully connected graph → BFS from node 0 visits all 5; disconnected graph → BFS from node 0 misses isolated node; Dijkstra on known graph → check distances match hand-computed values; Kruskal MST has exactly n-1 edges and minimum total weight.

**Sorting:** sort random 1000 ints with all 4 algorithms → verify output is non-decreasing; sort already-sorted input → no crash; sort single element → returns unchanged.

**RiskEngine:** constant-price stock → returns all zero, volatility = 0, drawdown = 0; two perfectly correlated stocks → correlation = 1.0 ± 1e-6; known return series → verify VaR against hand-computed value.

### 7.3 Memory Checks

```powershell
# Windows: compile with ASan (if MinGW supports it)
# Add to CMakeLists.txt (see Section 6.1):
#   add_compile_options(-fsanitize=address,undefined)
#   add_link_options(-fsanitize=address,undefined)
cmake --build build
.\build\run_tests.exe     # ASan will print leaks/overflows at process exit

# If MinGW ASan is broken, use WSL:
wsl                        # open WSL Ubuntu shell
cd /mnt/c/Users/.../quant-portfolio-risk-analyzer
cmake -S . -B build_wsl -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined"
cmake --build build_wsl
./build_wsl/run_tests
```

---

## 8. README.md Outline

```markdown
# Quant Portfolio & Risk Analyzer

CS2003 Capstone — FAST NUCES Islamabad, Fall 2026

## Project Description
...

## Architecture Overview
(paste the ASCII dependency diagram from PLAN.md Section 1.2)

## Feature Breakdown
(list all 13 menu options with one-line descriptions)

## Course Topic Coverage

| Topic | File | Feature | Notes |
|-------|------|---------|-------|
| Dynamic Array | ds/DynamicArray.hpp | Price/return series storage | O(1) amortised push |
| Doubly Linked List | ds/DoublyLinkedList.hpp | Transaction history | O(1) insert at both ends |
| Stack | ds/Stack.hpp | Undo/redo | ... |
| Circular Queue | ds/CircularQueue.hpp | Order queue + SMA | ... |
| BST | ds/BST.hpp | Ticker lookup | Degenerates on sorted input (demo) |
| AVL Tree | ds/AVLTree.hpp | Balanced ticker lookup | Stays O(log n) |
| Max/Min Heap | ds/MaxHeap.hpp / MinHeap.hpp | Top-K, price alerts, Prim, Dijkstra | ... |
| BFS / DFS | algo/GraphAlgo.hpp | Correlation clusters | ... |
| Dijkstra | algo/GraphAlgo.hpp | Shock propagation path | Correlation distances are non-negative (Bellman-Ford not needed) |
| Kruskal + Prim MST | algo/GraphAlgo.hpp | Market structure (Mantegna MST) | Kruskal uses UnionFind; Prim uses MinHeap |
| Sorting × 4 | algo/Sorting.hpp | Stock rankings, VaR sort | Benchmarked with chrono |
| Binary Search | algo/Searching.hpp | Date lookup in price series | Compared vs linear search |
| Merge Sort / Quick Sort | algo/Sorting.hpp | Recursive sort implementations | Recursion requirement |
| Recursive Backtracking | algo/Backtracking.hpp | Portfolio optimiser | Memoisation on (budget, index) |

**Topics not implemented:** B-Tree (AVL is sufficient for in-memory key lookup; B-Trees are optimised for disk I/O, irrelevant here). Bellman-Ford (all correlation distances are non-negative by construction, so Dijkstra is strictly better).

## Complexity Table

| Structure / Algorithm | Operation | Time Complexity |
|-----------------------|-----------|-----------------|
| DynamicArray | push_back | O(1) amortised |
| DynamicArray | access | O(1) |
| DoublyLinkedList | insert front/back | O(1) |
| Stack | push/pop | O(1) |
| CircularQueue | enqueue/dequeue | O(1) |
| BST | insert/search | O(h), O(n) worst |
| AVL Tree | insert/search | O(log n) |
| Heap | insert | O(log n) |
| Heap | extract_max/min | O(log n) |
| Heap | build_heap | O(n) |
| BFS / DFS | traversal | O(V + E) |
| Dijkstra (with heap) | shortest path | O((V + E) log V) |
| Kruskal | MST | O(E log E) |
| Prim (with heap) | MST | O((V + E) log V) |
| Insertion Sort | sort | O(n²) |
| Merge Sort | sort | O(n log n) |
| Quick Sort | sort | O(n log n) avg |
| Heap Sort | sort | O(n log n) |
| Binary Search | search | O(log n) |
| Backtracking optimiser | optimise | O(2^n) worst, memoised |

## Build & Run
(exact commands from Section 6.2 of PLAN.md)

## Group Members
| Name | GitHub | Modules |
|------|--------|---------|
| Sardar Hammad Khan | HammadKhan5014 | Integration, Graph DS + algos, CMake, CSVLoader |
| Manal Fida | manalfida111 | Linear DS, Stock, Transaction |
| Muhammad Waqar | TBD | BST, AVL, MaxHeap, MinHeap |
| Uzair Baig | UzairBaiig | Sorting, Searching, Benchmarks, RiskEngine, Backtracking |
```

---

## 9. Viva Preparation Pack

Each member creates `docs/viva/<name>.md`. Template:

### `docs/viva/hammad.md` (Hammad)

**Modules:** Graph (adjacency list), UnionFind, BFS/DFS/Dijkstra/Kruskal/Prim, CSVLoader, main.cpp, CMake

**Key design decisions:**
- Adjacency list (not matrix) because the correlation graph is sparse when a threshold is applied; matrix wastes O(V²) space.
- Kruskal chosen for simplicity of implementation alongside Prim to contrast the two approaches.
- Prim uses our own MinHeap to satisfy the "hierarchical structure in graph algo" requirement.

**Big-O per operation (Graph):**
- `add_node`: O(1) · `add_edge`: O(1) · `get_neighbors`: O(1) · BFS/DFS: O(V+E) · Dijkstra: O((V+E) log V) · Kruskal: O(E log E) · Prim: O((V+E) log V)

**Traced example — Kruskal on 5 stocks (A,B,C,D,E):**
```
Edges sorted by weight: (A,B,0.3), (C,D,0.5), (A,C,0.6), (B,D,0.7), (D,E,0.9)
Step 1: add (A,B) — no cycle (A and B in diff sets) → MST = {(A,B)}
Step 2: add (C,D) → MST = {(A,B),(C,D)}
Step 3: add (A,C) → no cycle → MST = {(A,B),(C,D),(A,C)}
Step 4: add (B,D) — cycle detected (A-B-D-C-A) → skip
Step 5: add (D,E) → MST = {(A,B),(C,D),(A,C),(D,E)} ← 4 edges for 5 nodes ✓
```

**Likely examiner questions:**
1. Why adjacency list and not matrix? What would change if you used a matrix?
2. Explain path compression in UnionFind.
3. Trace Dijkstra on a 4-node graph (examiner draws it on the board).
4. What would you change to find the maximum spanning tree instead of minimum?

**Live modification exercises:**
1. Modify `Dijkstra` to return the actual path (list of node IDs), not just distances.
2. Change `Kruskal` to find the **maximum** spanning tree.
3. Add `remove_edge` to `Graph` and update BFS to handle it.

---

### `docs/viva/manal.md` (Manal)

**Modules:** DynamicArray, DoublyLinkedList, Stack, CircularQueue, Stock, Transaction

**Key design decisions:**
- DynamicArray doubles capacity on resize (not grows by 1) → O(1) amortised push_back.
- Stack backed by DynamicArray (not linked list) for cache-friendly memory and O(1) top access.
- CircularQueue uses a fixed-size array with head/tail indices and a count — avoids wasted space.

**Big-O:**
- DynamicArray: push O(1) amortised, access O(1), resize O(n).
- DoublyLinkedList: insert front/back O(1), search O(n), delete (given node pointer) O(1).
- Stack: push/pop/peek O(1).
- CircularQueue: enqueue/dequeue O(1).

**Traced example — CircularQueue SMA(3) on prices [10, 11, 12, 13, 14]:**
```
Enqueue 10: window=[10]        → SMA = 10/1 = 10.0
Enqueue 11: window=[10,11]     → SMA = 21/2 = 10.5
Enqueue 12: window=[10,11,12]  → SMA = 33/3 = 11.0
Enqueue 13: 10 dequeued        → SMA = (11+12+13)/3 = 12.0
Enqueue 14: 11 dequeued        → SMA = (12+13+14)/3 = 13.0
```

**Likely examiner questions:**
1. Why double the capacity instead of adding a fixed amount?
2. How does the undo stack work? What is stored — the action or the full state?
3. Explain the rule of three: which of your classes need a destructor, copy constructor, and copy assignment?
4. What happens if you call pop on an empty stack?

**Live modification exercises:**
1. Implement `reverse()` on DoublyLinkedList in O(n) in-place.
2. Change Stack to support a `get_min()` operation in O(1) (classic interview problem).
3. Extend CircularQueue to also compute EMA (exponential moving average).

---

### `docs/viva/waqar.md` (Waqar)

**Modules:** BST, AVLTree, MaxHeap, MinHeap

**Key design decisions:**
- AVL over Red-Black for simplicity (fewer rotation cases to explain and implement).
- Heap stored as a 1-indexed array (parent at i, children at 2i and 2i+1) for O(1) index arithmetic.
- Both BST and AVL use the same `K, V` template so the same interface works for strings → ints.

**Big-O:**
- BST: insert/search O(h) where h = O(n) worst, O(log n) avg.
- AVL: insert/search O(log n) guaranteed.
- Heap insert: O(log n) · extract: O(log n) · build_heap: O(n).

**Traced example — AVL rotations inserting tickers in order: AAPL, AMZN, GOOG:**
```
Insert AAPL: root = AAPL, height = 1
Insert AMZN: AMZN > AAPL, right child → height(AAPL) = 2, balanced
Insert GOOG: GOOG > AMZN, right child → height(AAPL) = 3
  Balance factor(AAPL) = -2 → right-heavy → Left Rotation on AAPL
  Result: AMZN is new root, AAPL is left child, GOOG is right child, height = 2 ✓
```

**Likely examiner questions:**
1. What is the balance factor? When do you rotate left vs right vs left-right?
2. BST degeneration demo: insert 10 tickers in alphabetical order — what does the tree look like? What is the search time?
3. How does heapify-down work after extracting the max?
4. Why can't you use a BST inside the heap?

**Live modification exercises:**
1. Add `delete_min` to MinHeap.
2. Modify AVLTree to also store the subtree size (for order-statistics queries).
3. Find the kth-largest element using the heap in O(k log n).

---

### `docs/viva/uzair.md` (Uzair)

**Modules:** Sorting × 4, Searching (linear + binary), Benchmark harness, RiskEngine, Backtracking optimiser

**Key design decisions:**
- All sorts are templated with a `Comparator` parameter so they work on any type (doubles for prices, structs for stocks sorted by Sharpe).
- Historical VaR sorts returns with our own sort (not std::sort) to satisfy the requirement.
- Backtracking uses a 2D memo array indexed by (stock_index, remaining_budget_bucket) for memoisation.

**Big-O:**
- Insertion sort: O(n²) · Merge sort: O(n log n) · Quick sort: O(n log n) avg, O(n²) worst · Heap sort: O(n log n).
- Linear search: O(n) · Binary search: O(log n).
- VaR sort: O(n log n) · Beta calc: O(n) · Drawdown: O(n).
- Backtracking optimiser: O(2^n) without memo, O(n × B) with memo where B = budget buckets.

**Traced example — Historical VaR at 95%:**
```
Returns (sorted ascending): [-0.05, -0.04, -0.03, -0.02, 0.0, 0.01, 0.02, 0.03, 0.04, 0.05]
n = 10, 5th percentile index = floor(0.05 × 10) = 0
VaR 95% = |-0.05| = 5% (worst day loss)
CVaR 95% = average of bottom 5% = -0.05 (only 1 value here) = 5%
```

**Likely examiner questions:**
1. When does quick sort degrade to O(n²)? How do you choose a pivot to avoid it?
2. Explain what the Sharpe ratio measures and what goes in the numerator vs denominator.
3. Explain binary search precondition: why must the array be sorted?
4. Trace the backtracking optimiser on 3 stocks with a budget of 100.

**Live modification exercises:**
1. Modify `quick_sort` to use median-of-three pivot selection.
2. Extend `RiskEngine` to compute **rolling** 20-day volatility (hint: use CircularQueue).
3. Change VaR from historical to parametric (assume normal distribution).

---

## 10. Demo Script (10–15 minutes)

| Step | Presenter | Menu Option | Input to use | What to show |
|------|-----------|-------------|--------------|--------------|
| 1 | Hammad | 1. Load data | (auto) | 21 tickers loaded, days count |
| 2 | Manal | 2. View stock | AAPL | First/last 5 prices, mean return |
| 3 | Hammad | 13. BST vs AVL demo | (auto) | Print BST height ≈ 20, AVL height ≈ 5 |
| 4 | Waqar | 7. Top-K rankings | K=5, by Sharpe | MaxHeap extracting top 5, show heap changes |
| 5 | Uzair | 12. Sorting benchmarks | (auto) | Table of times for 4 algorithms × 3 input types |
| 6 | Manal | 3. Buy stock | AAPL, 10 shares | Order queued, then processed |
| 7 | Manal | 4. Undo last action | (auto) | Stack pop, portfolio reverts |
| 8 | Uzair | 6. Risk report | (auto) | VaR, Sharpe, beta, drawdown for portfolio |
| 9 | Hammad | 8. Correlation clusters | threshold=0.7 | BFS/DFS grouping, print clusters |
| 10 | Hammad | 9. Market MST | (auto) | Kruskal vs Prim edges + times |
| 11 | Hammad | 10. Shock path | AAPL → NVDA | Dijkstra path + distance |
| 12 | Uzair | 11. Optimise portfolio | budget=50000 | Backtracking picks best subset |
| 13 | Hammad | 5. Portfolio summary | (auto) | Transaction history (DLL traversal) |

**Before the demo:** pre-run `generate_data.py`, build in Release, do a dry run once so there are no surprises.

---

## 11. Risks and Mitigations

| Risk | Mitigation |
|------|-----------|
| Members on different OSes | All are Windows 11; keep CMake portable. If one member switches to WSL, the same CMake commands work. |
| Merge conflicts close to deadline | Each member owns clearly separate files; `main.cpp` and `CMakeLists.txt` are owned by Hammad only. Members should not edit these without coordinating. |
| A member falling behind | The phase plan has Phase 1 as a shared baseline. If Waqar is behind, Manal can stub-out the AVL/Heap with a simple sorted DynamicArray temporarily so integration is not blocked; Waqar replaces it before Phase 4. |
| Waqar's GitHub details unknown | Hammad leaves his module as a stub in `dev`; a placeholder header with `TODO` lets the rest of the program compile. Waqar pushes to his own branch when ready. |
| Generated data producing degenerate correlations | The generator uses `random.seed(42)` for reproducibility. If correlations are all near 0 (bad sector shocks), increase `SECTOR_SHOCK` to 0.6. If all near 1, decrease it. |
| CMake not finding MinGW on a member's machine | Use `-G "MinGW Makefiles"` explicitly; if that fails, use the fallback `g++` one-liner from Section 6.1. |
| Demo crashing on live input | Rehearse once with exact inputs from the demo script. Add `try/catch` around menu dispatch in `main.cpp` to print an error instead of crashing. |
| Running out of time | Minimum viable demo: menu options 1, 2, 3, 6, 7, 8 cover all four course modules. Prioritise these if Phase 3 runs long. |

---

*End of PLAN.md — awaiting approval before implementation begins.*
