#include <iostream>
#include <iomanip>
#include <string>
#include <functional>
#include <chrono>
#include <cmath>
#include <windows.h>

#include "ds/DynamicArray.hpp"
#include "ds/DoublyLinkedList.hpp"
#include "ds/Stack.hpp"
#include "ds/CircularQueue.hpp"
#include "ds/BST.hpp"
#include "ds/AVLTree.hpp"
#include "ds/MaxHeap.hpp"
#include "ds/MinHeap.hpp"
#include "ds/Graph.hpp"
#include "ds/UnionFind.hpp"

#include "algo/Sorting.hpp"
#include "algo/Searching.hpp"
#include "algo/GraphAlgo.hpp"
#include "algo/Backtracking.hpp"

#include "core/Transaction.hpp"
#include "core/Stock.hpp"
#include "core/RiskEngine.hpp"
#include "core/Portfolio.hpp"

#include "io/CSVLoader.hpp"
#include "io/PortfolioIO.hpp"

using namespace std;

static DynamicArray<Stock>                g_stocks;
static AVLTree<string, int>               g_tickerIdx;
static BST<string, int>                   g_bst;
static AVLTree<string, int>               g_avl_demo;
static Portfolio                          g_portfolio(100000.0);
static Graph                              g_corrGraph;
static Graph                              g_fullGraph;
static DynamicArray<DynamicArray<double>> g_corrMatrix;
static bool g_dataLoaded = false;
static bool g_graphBuilt = false;

static void print_menu() {
    cout << "\n╔═══════════════════════════════════════════════════╗\n";
    cout << "║   Quantitative Stock Portfolio & Risk Analyzer    ║\n";
    cout << "╠═══════════════════════════════════════════════════╣\n";
    cout << "║  1. Load market data                              ║\n";
    cout << "║  2. View stock / search ticker                    ║\n";
    cout << "║  3. Buy / Sell (queued orders)                    ║\n";
    cout << "║  4. Undo / Redo                                   ║\n";
    cout << "║  5. Portfolio summary & transaction history       ║\n";
    cout << "║  6. Risk report (VaR, Sharpe, beta, drawdown)     ║\n";
    cout << "║  7. Top-K rankings                                ║\n";
    cout << "║  8. Correlation clusters (BFS / DFS)              ║\n";
    cout << "║  9. Market MST (Kruskal vs Prim)                  ║\n";
    cout << "║ 10. Shock propagation path (Dijkstra)             ║\n";
    cout << "║ 11. Optimise portfolio (backtracking)             ║\n";
    cout << "║ 12. Sorting & search benchmarks                   ║\n";
    cout << "║ 13. BST vs AVL tree demo                          ║\n";
    cout << "║ 14. Save / Load portfolio                         ║\n";
    cout << "║  0. Exit                                          ║\n";
    cout << "╚═══════════════════════════════════════════════════╝\n";
    cout << "Choice: ";
}

static int find_stock(const string& ticker) {
    auto* node = g_tickerIdx.search(ticker);
    return node ? node->val : -1;
}

static double latest_price(const string& ticker) {
    int idx = find_stock(ticker);
    return idx >= 0 ? g_stocks[idx].last_price() : 0.0;
}

// Mantegna distance: d = sqrt(2*(1-rho)), used for MST and Dijkstra
static void build_graphs(double threshold = 0.6) {
    int n = g_stocks.size();
    g_corrMatrix.clear();
    g_corrMatrix.resize(n, DynamicArray<double>(n, 0.0));

    for (int i = 0; i < n; ++i)
        for (int j = i; j < n; ++j) {
            double rho = (i == j) ? 1.0 :
                RiskEngine::correlation(g_stocks[i].log_returns,
                                        g_stocks[j].log_returns);
            g_corrMatrix[i][j] = g_corrMatrix[j][i] = rho;
        }

    g_fullGraph.clear();
    for (int i = 0; i < n; ++i) g_fullGraph.add_node(g_stocks[i].ticker);
    for (int i = 0; i < n; ++i)
        for (int j = i+1; j < n; ++j) {
            double d = sqrt(2.0 * (1.0 - g_corrMatrix[i][j]));
            g_fullGraph.add_edge(i, j, d);
        }

    g_corrGraph.clear();
    for (int i = 0; i < n; ++i) g_corrGraph.add_node(g_stocks[i].ticker);
    for (int i = 0; i < n; ++i)
        for (int j = i+1; j < n; ++j)
            if (g_corrMatrix[i][j] > threshold)
                g_corrGraph.add_edge(i, j, g_corrMatrix[i][j]);

    g_graphBuilt = true;
}

static void menu_load() {
    string dir;
    cout << "Data directory [data]: ";
    getline(cin, dir);
    while (!dir.empty() && (dir.back() == ' ' || dir.back() == '\r' || dir.back() == '\n'))
        dir.pop_back();
    if (dir.empty()) dir = "data";

    g_stocks = load_all_stocks(dir);
    if (g_stocks.empty()) {
        cout << "No CSV files found in '" << dir << "'.\n";
        cout << "Run: python tools/generate_data.py\n";
        return;
    }
    for (int i = 0; i < g_stocks.size(); ++i) {
        g_tickerIdx.insert(g_stocks[i].ticker, i);
        g_bst.insert(g_stocks[i].ticker, i);
        g_avl_demo.insert(g_stocks[i].ticker, i);
    }
    cout << "\nLoaded " << g_stocks.size() << " tickers:\n";
    for (int i = 0; i < g_stocks.size(); ++i) {
        cout << "  " << left << setw(8) << g_stocks[i].ticker
             << " : " << g_stocks[i].num_days() << " days  ["
             << g_stocks[i].dates[0] << " .. "
             << g_stocks[i].dates[g_stocks[i].dates.size()-1] << "]\n";
    }
    g_dataLoaded = true;
    g_graphBuilt = false;
}

static void menu_view() {
    cout << "Ticker: ";
    string t; getline(cin, t);
    int idx = find_stock(t);
    if (idx < 0) { cout << "Ticker not found.\n"; return; }
    const Stock& s = g_stocks[idx];

    cout << "\n=== " << s.ticker << " [" << s.sector << "] ===\n";
    cout << "Days loaded : " << s.num_days() << "\n";
    cout << "Date range  : " << s.dates[0] << " .. " << s.dates[s.dates.size()-1] << "\n";
    cout << "Latest close: $" << fixed << setprecision(2) << s.last_price() << "\n";

    if (s.log_returns.size() > 0) {
        cout << "Mean daily return : " << setprecision(5) << RiskEngine::mean(s.log_returns) << "\n";
        cout << "Annual volatility : " << setprecision(4) << RiskEngine::volatility_annual(s.log_returns)*100 << "%\n";
        cout << "Sharpe ratio      : " << setprecision(3) << RiskEngine::sharpe(s.log_returns) << "\n";
        cout << "Max drawdown      : " << setprecision(2) << RiskEngine::max_drawdown(s.closes)*100 << "%\n";
    }

    int n = s.closes.size();
    cout << "\nFirst 5 closes: ";
    for (int i = 0; i < 5 && i < n; ++i)
        cout << setprecision(2) << s.closes[i] << "  ";
    cout << "\nLast  5 closes: ";
    for (int i = (n>5 ? n-5 : 0); i < n; ++i)
        cout << setprecision(2) << s.closes[i] << "  ";
    cout << "\n";

    if (n >= 20) {
        CircularQueue<double> win(20);
        for (int i = n-20; i < n; ++i) win.enqueue_sliding(s.closes[i]);
        cout << "20-day SMA (latest): $" << setprecision(2) << compute_sma(win) << "\n";
    }

    cout << "\nSearch a date (YYYY-MM-DD, blank to skip): ";
    string dt; getline(cin, dt);
    if (!dt.empty()) {
        int pos = binary_search_nearest_date(s.dates, dt);
        if (pos >= 0)
            cout << "Nearest date: " << s.dates[pos] << "  Close: $" << s.closes[pos] << "\n";
    }
}

static void menu_trade() {
    cout << "Action (buy/sell): ";
    string act; getline(cin, act);
    TxType type = (act == "buy" || act == "b") ? TxType::BUY : TxType::SELL;

    cout << "Ticker: ";
    string t; getline(cin, t);
    if (find_stock(t) < 0) { cout << "Unknown ticker.\n"; return; }

    cout << "Shares: ";
    string ns; getline(cin, ns);
    int shares = 0;
    try { shares = stoi(ns); } catch (...) { cout << "Invalid.\n"; return; }
    if (shares <= 0) { cout << "Shares must be > 0.\n"; return; }

    Transaction tx;
    tx.type       = type;
    tx.ticker     = t;
    tx.shares     = shares;
    tx.price_each = 0;
    tx.date       = g_stocks[find_stock(t)].dates.back();

    cout << "Queue immediately (q) or execute now (e)? ";
    string mode; getline(cin, mode);
    if (mode == "q") {
        g_portfolio.queue_order(tx);
        cout << "Order queued. (" << g_portfolio.pending_count() << " pending)\n";
        cout << "Process queue now? (y/n): ";
        string yn; getline(cin, yn);
        if (yn == "y") {
            int n = g_portfolio.process_pending(latest_price);
            cout << n << " order(s) processed.\n";
        }
    } else {
        tx.price_each = latest_price(t);
        g_portfolio.execute(tx);
    }
}

static void menu_undo_redo() {
    cout << "u = undo, r = redo: ";
    string c; getline(cin, c);
    if (c == "u") { if (!g_portfolio.undo()) cout << "Nothing to undo.\n"; }
    else if (c == "r") { if (!g_portfolio.redo()) cout << "Nothing to redo.\n"; }
    else cout << "Invalid choice.\n";
}

static void menu_summary() {
    g_portfolio.print_holdings();
    cout << "\nPortfolio value: $" << fixed << setprecision(2)
         << g_portfolio.value(latest_price) << "\n";
    g_portfolio.print_history();

    cout << "\nHistory reverse? (y/n): ";
    string yn; getline(cin, yn);
    if (yn == "y") g_portfolio.print_history_reverse();
}

static void menu_risk() {
    int idx_mkt = find_stock("INDEX");
    if (idx_mkt < 0) { cout << "INDEX not found — load data first.\n"; return; }
    const DynamicArray<double>& mkt_r = g_stocks[idx_mkt].log_returns;

    cout << "\n" << left
         << setw(8)  << "Ticker"
         << setw(10) << "Sharpe"
         << setw(12) << "Ann.Vol(%)"
         << setw(10) << "Beta"
         << setw(12) << "VaR95(%)"
         << setw(12) << "CVaR95(%)"
         << setw(12) << "MaxDD(%)" << "\n";
    cout << string(76, '-') << "\n";
    for (int i = 0; i < g_stocks.size(); ++i) {
        const auto& s = g_stocks[i];
        if (s.log_returns.empty()) continue;
        cout << fixed << setprecision(2) << left
             << setw(8)  << s.ticker
             << setw(10) << RiskEngine::sharpe(s.log_returns)
             << setw(12) << RiskEngine::volatility_annual(s.log_returns)*100
             << setw(10) << RiskEngine::beta(s.log_returns, mkt_r)
             << setw(12) << RiskEngine::historical_var(s.log_returns, 0.95)*100
             << setw(12) << RiskEngine::cvar(s.log_returns, 0.95)*100
             << setw(12) << RiskEngine::max_drawdown(s.closes)*100 << "\n";
    }
}

static void menu_topk() {
    struct StockMetric {
        double value; string ticker;
        bool operator<(const StockMetric& o) const { return value < o.value; }
        bool operator>(const StockMetric& o) const { return value > o.value; }
    };

    cout << "K: ";
    string ks; getline(cin, ks);
    int K = 5; try { K = stoi(ks); } catch (...) {}

    cout << "Metric (1=Sharpe 2=Return 3=Volatility 4=Gainers 5=Losers): ";
    string ms; getline(cin, ms);
    int metric = 1; try { metric = stoi(ms); } catch (...) {}

    MaxHeap<StockMetric> heap;

    for (int i = 0; i < g_stocks.size(); ++i) {
        const auto& s = g_stocks[i];
        if (s.log_returns.empty()) continue;
        double v = 0;
        if      (metric == 1) v = RiskEngine::sharpe(s.log_returns);
        else if (metric == 2) v = RiskEngine::mean(s.log_returns) * 252;
        else if (metric == 3) v = RiskEngine::volatility_annual(s.log_returns);
        else if (metric == 4) v = RiskEngine::mean(s.log_returns);
        else if (metric == 5) v = -RiskEngine::mean(s.log_returns); // negate so highest loss ranks first
        heap.insert({v, s.ticker});
    }

    string labels[] = {"", "by Sharpe", "by Annual Return", "by Volatility", "Gainers", "Losers"};
    cout << "\nTop-" << K << " " << (metric <= 5 ? labels[metric] : "") << ":\n";
    for (int i = 0; i < K && !heap.empty(); ++i) {
        auto e = heap.extract_max();
        cout << "  " << i+1 << ". " << left << setw(8) << e.ticker
             << " : " << fixed << setprecision(4) << e.value << "\n";
    }
}

static void menu_clusters() {
    cout << "Correlation threshold (e.g. 0.6): ";
    string ts; getline(cin, ts);
    double thr = 0.6; try { thr = stod(ts); } catch (...) {}

    build_graphs(thr);

    cout << "\n--- BFS Clusters (rho > " << thr << ") ---\n";
    auto bfs_comps = find_components(g_corrGraph);
    for (int c = 0; c < bfs_comps.size(); ++c) {
        cout << "  Cluster " << c+1 << ": ";
        for (int j = 0; j < bfs_comps[c].size(); ++j)
            cout << g_corrGraph.label(bfs_comps[c][j]) << " ";
        cout << "\n";
    }

    cout << "\n--- DFS from first node ---\n";
    auto dfs_order = dfs(g_corrGraph, 0);
    cout << "  DFS order: ";
    for (int i = 0; i < dfs_order.size(); ++i)
        cout << g_corrGraph.label(dfs_order[i]) << " ";
    cout << "\n";
}

static void menu_mst() {
    if (!g_graphBuilt) build_graphs();

    cout << "\n--- Kruskal MST ---\n";
    auto t0 = chrono::high_resolution_clock::now();
    auto krust = kruskal(g_fullGraph);
    auto t1 = chrono::high_resolution_clock::now();
    double krust_ms = chrono::duration<double, milli>(t1-t0).count();

    double krust_total = 0;
    for (int i = 0; i < krust.size(); ++i) {
        krust_total += krust[i].weight;
        cout << "  " << setw(8) << g_fullGraph.label(krust[i].u)
             << " -- " << setw(8) << g_fullGraph.label(krust[i].v)
             << "  d=" << fixed << setprecision(4) << krust[i].weight << "\n";
    }
    cout << "  Total weight: " << krust_total << "  Time: " << krust_ms << " ms\n";

    cout << "\n--- Prim MST ---\n";
    auto t2 = chrono::high_resolution_clock::now();
    auto prim_mst = prim(g_fullGraph);
    auto t3 = chrono::high_resolution_clock::now();
    double prim_ms = chrono::duration<double, milli>(t3-t2).count();

    double prim_total = 0;
    for (int i = 0; i < prim_mst.size(); ++i) {
        prim_total += prim_mst[i].weight;
        cout << "  " << setw(8) << g_fullGraph.label(prim_mst[i].u)
             << " -- " << setw(8) << g_fullGraph.label(prim_mst[i].v)
             << "  d=" << fixed << setprecision(4) << prim_mst[i].weight << "\n";
    }
    cout << "  Total weight: " << prim_total << "  Time: " << prim_ms << " ms\n";
    cout << "\nKruskal: " << krust_ms << " ms   Prim: " << prim_ms << " ms\n";
}

static void menu_shock() {
    if (!g_graphBuilt) build_graphs();
    cout << "Source ticker: ";
    string src; getline(cin, src);
    cout << "Destination ticker: ";
    string dst; getline(cin, dst);

    int si = find_stock(src), di = find_stock(dst);
    if (si < 0 || di < 0) { cout << "Unknown ticker.\n"; return; }

    auto res  = dijkstra(g_fullGraph, si);
    auto path = get_path(res, di);

    cout << "\nShortest correlation path: ";
    for (int i = 0; i < path.size(); ++i) {
        if (i > 0) cout << " → ";
        cout << g_fullGraph.label(path[i]);
    }
    cout << "\nTotal distance (d = √(2(1-ρ))): "
         << fixed << setprecision(4) << res.dist[di] << "\n";
    cout << "Equivalent correlation: "
         << setprecision(4) << (1.0 - 0.5*res.dist[di]*res.dist[di]) << "\n";
}

static void menu_optimise() {
    cout << "Budget ($): ";
    string bs; getline(cin, bs);
    double budget = 10000; try { budget = stod(bs); } catch (...) {}

    DynamicArray<StockCandidate> cands;
    for (int i = 0; i < g_stocks.size(); ++i) {
        const auto& s = g_stocks[i];
        if (s.ticker == "INDEX" || s.log_returns.empty()) continue;
        double price = s.last_price();
        if (price <= 0 || price > budget) continue;
        cands.push_back({s.ticker, price,
                         RiskEngine::mean(s.log_returns),
                         RiskEngine::volatility_annual(s.log_returns)});
    }

    cout << "Optimising over " << cands.size() << " candidates...\n";
    PortfolioOptimiser opt(cands, budget);
    auto result = opt.optimise();

    cout << "\n=== Optimal Portfolio ===\n";
    cout << "Total cost   : $" << fixed << setprecision(2) << result.total_cost << "\n";
    cout << "Exp return   : " << setprecision(5) << result.exp_return << "\n";
    cout << "Approx Sharpe: " << setprecision(3) << result.sharpe << "\n";
    cout << "Stocks selected:\n";
    for (int i = 0; i < result.tickers.size(); ++i)
        cout << "  " << result.tickers[i] << "  x" << result.shares[i] << "\n";
}

static void menu_benchmarks() {
    benchmark_sorting();
    benchmark_search();
}

static void menu_bst_avl() {
    cout << "\n=== BST vs AVL Tree Demo ===\n";
    cout << "Inserting tickers in sorted (alphabetical) order...\n";

    DynamicArray<string> tickers;
    g_tickerIdx.inorder([&](const string& k, const int&) {
        tickers.push_back(k);
    });

    BST<string, int>    demo_bst;
    AVLTree<string, int> demo_avl;

    cout << "Inserting " << tickers.size() << " tickers:\n";
    for (int i = 0; i < tickers.size(); ++i) {
        demo_bst.insert(tickers[i], i);
        demo_avl.insert(tickers[i], i);
        if (i < 5 || i == tickers.size()-1)
            cout << "  After \"" << tickers[i] << "\":"
                 << "  BST height=" << demo_bst.height()
                 << "  AVL height=" << demo_avl.height() << "\n";
    }
    cout << "\nFinal:\n";
    cout << "  BST height: " << demo_bst.height()
         << "  (expected ~" << tickers.size() << " for sorted input)\n";
    cout << "  AVL height: " << demo_avl.height()
         << "  (expected ~log2(" << tickers.size() << ") = "
         << (int)(log2(tickers.size()+1)+1) << ")\n";
    cout << "\nSearch 'MSFT' — BST: "
         << (demo_bst.contains("MSFT") ? "found" : "not found")
         << "  AVL: "
         << (demo_avl.contains("MSFT") ? "found" : "not found") << "\n";
}

static void menu_save_load() {
    cout << "s = save, l = load: ";
    string c; getline(cin, c);
    if (c == "s") {
        cout << "Filename [portfolio.txt]: ";
        string fn; getline(cin, fn);
        if (fn.empty()) fn = "portfolio.txt";
        save_portfolio(g_portfolio, fn);
    } else {
        cout << "Filename [portfolio.txt]: ";
        string fn; getline(cin, fn);
        if (fn.empty()) fn = "portfolio.txt";
        load_portfolio(g_portfolio, fn, latest_price);
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    cout << "=== Quantitative Stock Portfolio & Risk Analyzer ===\n";
    cout << "Built for CS2003 | FAST-NUCES Islamabad | Nov 2026\n";
    cout << "Tip: Run 'python tools/generate_data.py' first if data/ is empty.\n";

    string line;
    while (true) {
        print_menu();
        if (!getline(cin, line)) break;
        int choice = -1;
        try { choice = stoi(line); } catch (...) {}

        if (!g_dataLoaded && choice > 1 && choice != 12 && choice != 0) {
            cout << "Please load data first (option 1).\n";
            continue;
        }

        switch (choice) {
            case 0:  cout << "Goodbye.\n"; return 0;
            case 1:  menu_load();       break;
            case 2:  menu_view();       break;
            case 3:  menu_trade();      break;
            case 4:  menu_undo_redo();  break;
            case 5:  menu_summary();    break;
            case 6:  menu_risk();       break;
            case 7:  menu_topk();       break;
            case 8:  menu_clusters();   break;
            case 9:  menu_mst();        break;
            case 10: menu_shock();      break;
            case 11: menu_optimise();   break;
            case 12: menu_benchmarks(); break;
            case 13: menu_bst_avl();    break;
            case 14: menu_save_load();  break;
            default: cout << "Invalid choice.\n";
        }
    }
    return 0;
}
