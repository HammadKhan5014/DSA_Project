#include <iostream>
#include <iomanip>
#include <string>
#include <functional>
#include <chrono>
#include <cmath>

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

// ─── Global State ────────────────────────────────────────────────────────────
static DynamicArray<Stock>              g_stocks;
static AVLTree<std::string, int>        g_tickerIdx;  // ticker -> index in g_stocks
static BST<std::string, int>            g_bst;        // for BST vs AVL demo
static AVLTree<std::string, int>        g_avl_demo;   // for BST vs AVL demo
static Portfolio                        g_portfolio(100000.0);
static Graph                            g_corrGraph;  // threshold-filtered graph
static Graph                            g_fullGraph;  // all pairs (for MST / Dijkstra)
static DynamicArray<DynamicArray<double>> g_corrMatrix;
static bool g_dataLoaded  = false;
static bool g_graphBuilt  = false;

// ─── Helpers ─────────────────────────────────────────────────────────────────
static void print_menu() {
    std::cout << "\n╔═══════════════════════════════════════════════════╗\n";
    std::cout << "║   Quantitative Stock Portfolio & Risk Analyzer    ║\n";
    std::cout << "╠═══════════════════════════════════════════════════╣\n";
    std::cout << "║  1. Load market data                              ║\n";
    std::cout << "║  2. View stock / search ticker                    ║\n";
    std::cout << "║  3. Buy / Sell (queued orders)                    ║\n";
    std::cout << "║  4. Undo / Redo                                   ║\n";
    std::cout << "║  5. Portfolio summary & transaction history       ║\n";
    std::cout << "║  6. Risk report (VaR, Sharpe, beta, drawdown)    ║\n";
    std::cout << "║  7. Top-K rankings                                ║\n";
    std::cout << "║  8. Correlation clusters (BFS / DFS)              ║\n";
    std::cout << "║  9. Market MST (Kruskal vs Prim)                  ║\n";
    std::cout << "║ 10. Shock propagation path (Dijkstra)             ║\n";
    std::cout << "║ 11. Optimise portfolio (backtracking)             ║\n";
    std::cout << "║ 12. Sorting & search benchmarks                   ║\n";
    std::cout << "║ 13. BST vs AVL tree demo                          ║\n";
    std::cout << "║ 14. Save / Load portfolio                         ║\n";
    std::cout << "║  0. Exit                                          ║\n";
    std::cout << "╚═══════════════════════════════════════════════════╝\n";
    std::cout << "Choice: ";
}

static int find_stock(const std::string& ticker) {
    auto* node = g_tickerIdx.search(ticker);
    return node ? node->val : -1;
}

static double latest_price(const std::string& ticker) {
    int idx = find_stock(ticker);
    return idx >= 0 ? g_stocks[idx].last_price() : 0.0;
}

// Build full correlation graph (all pairs) and filtered graph (rho > threshold)
static void build_graphs(double threshold = 0.6) {
    int n = g_stocks.size();
    g_corrMatrix.clear();
    g_corrMatrix.resize(n, DynamicArray<double>(n, 0.0));

    // Compute correlation matrix
    for (int i = 0; i < n; ++i)
        for (int j = i; j < n; ++j) {
            double rho = (i == j) ? 1.0 :
                RiskEngine::correlation(g_stocks[i].log_returns,
                                        g_stocks[j].log_returns);
            g_corrMatrix[i][j] = g_corrMatrix[j][i] = rho;
        }

    // Build full graph (Mantegna correlation distance: d = sqrt(2*(1-rho)))
    g_fullGraph.clear();
    for (int i = 0; i < n; ++i) g_fullGraph.add_node(g_stocks[i].ticker);
    for (int i = 0; i < n; ++i)
        for (int j = i+1; j < n; ++j) {
            double rho = g_corrMatrix[i][j];
            double d   = std::sqrt(2.0 * (1.0 - rho));
            g_fullGraph.add_edge(i, j, d);
        }

    // Build threshold graph: edge only if rho > threshold
    g_corrGraph.clear();
    for (int i = 0; i < n; ++i) g_corrGraph.add_node(g_stocks[i].ticker);
    for (int i = 0; i < n; ++i)
        for (int j = i+1; j < n; ++j)
            if (g_corrMatrix[i][j] > threshold)
                g_corrGraph.add_edge(i, j, g_corrMatrix[i][j]);

    g_graphBuilt = true;
}

// ─── Menu Handlers ───────────────────────────────────────────────────────────

// 1. Load market data
static void menu_load() {
    std::string dir;
    std::cout << "Data directory [data]: ";
    std::getline(std::cin, dir);
    if (dir.empty()) dir = "data";

    g_stocks = load_all_stocks(dir);
    if (g_stocks.empty()) {
        std::cout << "No CSV files found in '" << dir << "'.\n";
        std::cout << "Run: python tools/generate_data.py\n";
        return;
    }
    // Build AVL index and demo BST/AVL
    for (int i = 0; i < g_stocks.size(); ++i) {
        g_tickerIdx.insert(g_stocks[i].ticker, i);
        g_bst.insert(g_stocks[i].ticker, i);
        g_avl_demo.insert(g_stocks[i].ticker, i);
    }
    std::cout << "\nLoaded " << g_stocks.size() << " tickers:\n";
    for (int i = 0; i < g_stocks.size(); ++i) {
        std::cout << "  " << std::left << std::setw(8) << g_stocks[i].ticker
                  << " : " << g_stocks[i].num_days() << " days  ["
                  << g_stocks[i].dates[0] << " .. "
                  << g_stocks[i].dates[g_stocks[i].dates.size()-1] << "]\n";
    }
    g_dataLoaded = true;
    g_graphBuilt = false;
}

// 2. View stock / search ticker
static void menu_view() {
    std::cout << "Ticker: ";
    std::string t; std::getline(std::cin, t);
    int idx = find_stock(t);
    if (idx < 0) { std::cout << "Ticker not found.\n"; return; }
    const Stock& s = g_stocks[idx];

    std::cout << "\n=== " << s.ticker << " [" << s.sector << "] ===\n";
    std::cout << "Days loaded : " << s.num_days() << "\n";
    std::cout << "Date range  : " << s.dates[0] << " .. "
              << s.dates[s.dates.size()-1] << "\n";
    std::cout << "Latest close: $" << std::fixed << std::setprecision(2)
              << s.last_price() << "\n";

    if (s.log_returns.size() > 0) {
        double m   = RiskEngine::mean(s.log_returns);
        double vol = RiskEngine::volatility_annual(s.log_returns);
        double sh  = RiskEngine::sharpe(s.log_returns);
        double mdd = RiskEngine::max_drawdown(s.closes);
        std::cout << "Mean daily return : " << std::setprecision(5) << m << "\n";
        std::cout << "Annual volatility : " << std::setprecision(4) << vol*100 << "%\n";
        std::cout << "Sharpe ratio      : " << std::setprecision(3) << sh << "\n";
        std::cout << "Max drawdown      : " << std::setprecision(2) << mdd*100 << "%\n";
    }

    // Show first/last 5 closes
    int n = s.closes.size();
    std::cout << "\nFirst 5 closes: ";
    for (int i = 0; i < 5 && i < n; ++i)
        std::cout << std::setprecision(2) << s.closes[i] << "  ";
    std::cout << "\nLast  5 closes: ";
    for (int i = (n>5 ? n-5 : 0); i < n; ++i)
        std::cout << std::setprecision(2) << s.closes[i] << "  ";
    std::cout << "\n";

    // 20-day SMA using CircularQueue
    if (n >= 20) {
        CircularQueue<double> win(20);
        for (int i = n-20; i < n; ++i) win.enqueue_sliding(s.closes[i]);
        std::cout << "20-day SMA (latest): $" << std::setprecision(2)
                  << compute_sma(win) << "\n";
    }

    // Binary search for a date
    std::cout << "\nSearch a date (YYYY-MM-DD, blank to skip): ";
    std::string dt; std::getline(std::cin, dt);
    if (!dt.empty()) {
        int pos = binary_search_nearest_date(s.dates, dt);
        if (pos >= 0)
            std::cout << "Nearest date: " << s.dates[pos]
                      << "  Close: $" << s.closes[pos] << "\n";
    }
}

// 3. Buy / Sell
static void menu_trade() {
    std::cout << "Action (buy/sell): ";
    std::string act; std::getline(std::cin, act);
    TxType type = (act == "buy" || act == "b") ? TxType::BUY : TxType::SELL;

    std::cout << "Ticker: ";
    std::string t; std::getline(std::cin, t);
    if (find_stock(t) < 0) { std::cout << "Unknown ticker.\n"; return; }

    std::cout << "Shares: ";
    std::string ns; std::getline(std::cin, ns);
    int shares = 0;
    try { shares = std::stoi(ns); } catch (...) { std::cout << "Invalid.\n"; return; }
    if (shares <= 0) { std::cout << "Shares must be > 0.\n"; return; }

    Transaction tx;
    tx.type    = type;
    tx.ticker  = t;
    tx.shares  = shares;
    tx.price_each = 0; // set when processed
    tx.date    = g_stocks[find_stock(t)].dates.back();

    std::cout << "Queue immediately (q) or execute now (e)? ";
    std::string mode; std::getline(std::cin, mode);
    if (mode == "q") {
        g_portfolio.queue_order(tx);
        std::cout << "Order queued. (" << g_portfolio.pending_count() << " pending)\n";
        std::cout << "Process queue now? (y/n): ";
        std::string yn; std::getline(std::cin, yn);
        if (yn == "y") {
            int n = g_portfolio.process_pending(latest_price);
            std::cout << n << " order(s) processed.\n";
        }
    } else {
        tx.price_each = latest_price(t);
        g_portfolio.execute(tx);
    }
}

// 4. Undo / Redo
static void menu_undo_redo() {
    std::cout << "u = undo, r = redo: ";
    std::string c; std::getline(std::cin, c);
    if (c == "u") { if (!g_portfolio.undo()) std::cout << "Nothing to undo.\n"; }
    else if (c == "r") { if (!g_portfolio.redo()) std::cout << "Nothing to redo.\n"; }
    else std::cout << "Invalid choice.\n";
}

// 5. Portfolio summary
static void menu_summary() {
    g_portfolio.print_holdings();
    std::cout << "\nPortfolio value: $" << std::fixed << std::setprecision(2)
              << g_portfolio.value(latest_price) << "\n";
    g_portfolio.print_history();

    std::cout << "\nHistory reverse? (y/n): ";
    std::string yn; std::getline(std::cin, yn);
    if (yn == "y") g_portfolio.print_history_reverse();
}

// 6. Risk report
static void menu_risk() {
    // Build weighted portfolio return series
    int idx_mkt = find_stock("INDEX");
    if (idx_mkt < 0) { std::cout << "INDEX not found — load data first.\n"; return; }
    const DynamicArray<double>& mkt_r = g_stocks[idx_mkt].log_returns;

    // Print per-stock risk metrics for all loaded stocks
    std::cout << "\n" << std::left
              << std::setw(8) << "Ticker"
              << std::setw(10) << "Sharpe"
              << std::setw(12) << "Ann.Vol(%)"
              << std::setw(10) << "Beta"
              << std::setw(12) << "VaR95(%)"
              << std::setw(12) << "CVaR95(%)"
              << std::setw(12) << "MaxDD(%)" << "\n";
    std::cout << std::string(76, '-') << "\n";
    for (int i = 0; i < g_stocks.size(); ++i) {
        const auto& s = g_stocks[i];
        if (s.log_returns.empty()) continue;
        double sh  = RiskEngine::sharpe(s.log_returns);
        double vol = RiskEngine::volatility_annual(s.log_returns)*100;
        double b   = RiskEngine::beta(s.log_returns, mkt_r);
        double var = RiskEngine::historical_var(s.log_returns, 0.95)*100;
        double cv  = RiskEngine::cvar(s.log_returns, 0.95)*100;
        double mdd = RiskEngine::max_drawdown(s.closes)*100;
        std::cout << std::fixed << std::setprecision(2)
                  << std::left << std::setw(8) << s.ticker
                  << std::setw(10) << sh
                  << std::setw(12) << vol
                  << std::setw(10) << b
                  << std::setw(12) << var
                  << std::setw(12) << cv
                  << std::setw(12) << mdd << "\n";
    }
}

// 7. Top-K rankings
static void menu_topk() {
    struct StockMetric {
        double value; std::string ticker;
        bool operator<(const StockMetric& o) const { return value < o.value; }
        bool operator>(const StockMetric& o) const { return value > o.value; }
    };

    std::cout << "K: ";
    std::string ks; std::getline(std::cin, ks);
    int K = 5; try { K = std::stoi(ks); } catch (...) {}

    std::cout << "Metric (1=Sharpe 2=Return 3=Volatility 4=Gainers 5=Losers): ";
    std::string ms; std::getline(std::cin, ms);
    int metric = 1; try { metric = std::stoi(ms); } catch (...) {}

    MaxHeap<StockMetric> heap;
    MinHeap<StockMetric> minheap;

    for (int i = 0; i < g_stocks.size(); ++i) {
        const auto& s = g_stocks[i];
        if (s.log_returns.empty()) continue;
        double v = 0;
        if      (metric == 1) v = RiskEngine::sharpe(s.log_returns);
        else if (metric == 2) v = RiskEngine::mean(s.log_returns) * 252;
        else if (metric == 3) v = RiskEngine::volatility_annual(s.log_returns);
        else if (metric == 4) v = RiskEngine::mean(s.log_returns); // gainers
        else if (metric == 5) v = -RiskEngine::mean(s.log_returns); // losers (flip)
        heap.insert({v, s.ticker});
        minheap.insert({v, s.ticker});
    }

    std::cout << "\nTop-" << K << " ";
    std::string labels[] = {"", "by Sharpe", "by Annual Return", "by Volatility",
                             "Gainers", "Losers"};
    std::cout << (metric <= 5 ? labels[metric] : "") << ":\n";

    // Use MaxHeap for top (highest value)
    for (int i = 0; i < K && !heap.empty(); ++i) {
        auto e = heap.extract_max();
        std::cout << "  " << i+1 << ". " << std::left << std::setw(8) << e.ticker
                  << " : " << std::fixed << std::setprecision(4) << e.value << "\n";
    }
}

// 8. Correlation clusters (BFS/DFS)
static void menu_clusters() {
    std::cout << "Correlation threshold (e.g. 0.6): ";
    std::string ts; std::getline(std::cin, ts);
    double thr = 0.6; try { thr = std::stod(ts); } catch (...) {}

    build_graphs(thr);

    std::cout << "\n--- BFS Clusters (rho > " << thr << ") ---\n";
    auto bfs_comps = find_components(g_corrGraph);
    for (int c = 0; c < bfs_comps.size(); ++c) {
        std::cout << "  Cluster " << c+1 << ": ";
        for (int j = 0; j < bfs_comps[c].size(); ++j)
            std::cout << g_corrGraph.label(bfs_comps[c][j]) << " ";
        std::cout << "\n";
    }

    std::cout << "\n--- DFS from first node ---\n";
    auto dfs_order = dfs(g_corrGraph, 0);
    std::cout << "  DFS order: ";
    for (int i = 0; i < dfs_order.size(); ++i)
        std::cout << g_corrGraph.label(dfs_order[i]) << " ";
    std::cout << "\n";
}

// 9. Market MST
static void menu_mst() {
    if (!g_graphBuilt) build_graphs();
    std::cout << "\n--- Kruskal MST ---\n";
    auto t0 = std::chrono::high_resolution_clock::now();
    auto krust = kruskal(g_fullGraph);
    auto t1 = std::chrono::high_resolution_clock::now();
    double krust_ms = std::chrono::duration<double,std::milli>(t1-t0).count();

    double krust_total = 0;
    for (int i = 0; i < krust.size(); ++i) {
        krust_total += krust[i].weight;
        std::cout << "  " << std::setw(8) << g_fullGraph.label(krust[i].u)
                  << " -- " << std::setw(8) << g_fullGraph.label(krust[i].v)
                  << "  d=" << std::fixed << std::setprecision(4) << krust[i].weight << "\n";
    }
    std::cout << "  Total weight: " << krust_total << "  Time: " << krust_ms << " ms\n";

    std::cout << "\n--- Prim MST ---\n";
    auto t2 = std::chrono::high_resolution_clock::now();
    auto prim_mst = prim(g_fullGraph);
    auto t3 = std::chrono::high_resolution_clock::now();
    double prim_ms = std::chrono::duration<double,std::milli>(t3-t2).count();

    double prim_total = 0;
    for (int i = 0; i < prim_mst.size(); ++i) {
        prim_total += prim_mst[i].weight;
        std::cout << "  " << std::setw(8) << g_fullGraph.label(prim_mst[i].u)
                  << " -- " << std::setw(8) << g_fullGraph.label(prim_mst[i].v)
                  << "  d=" << std::fixed << std::setprecision(4) << prim_mst[i].weight << "\n";
    }
    std::cout << "  Total weight: " << prim_total << "  Time: " << prim_ms << " ms\n";
    std::cout << "\nKruskal: " << krust_ms << " ms   Prim: " << prim_ms << " ms\n";
}

// 10. Shock path (Dijkstra)
static void menu_shock() {
    if (!g_graphBuilt) build_graphs();
    std::cout << "Source ticker: ";
    std::string src; std::getline(std::cin, src);
    std::cout << "Destination ticker: ";
    std::string dst; std::getline(std::cin, dst);

    int si = find_stock(src), di = find_stock(dst);
    if (si < 0 || di < 0) { std::cout << "Unknown ticker.\n"; return; }

    auto res  = dijkstra(g_fullGraph, si);
    auto path = get_path(res, di);

    std::cout << "\nShortest correlation path: ";
    for (int i = 0; i < path.size(); ++i) {
        if (i > 0) std::cout << " → ";
        std::cout << g_fullGraph.label(path[i]);
    }
    std::cout << "\nTotal distance (d = √(2(1-ρ))): "
              << std::fixed << std::setprecision(4) << res.dist[di] << "\n";
    std::cout << "Equivalent correlation: "
              << std::setprecision(4) << (1.0 - 0.5*res.dist[di]*res.dist[di]) << "\n";
}

// 11. Portfolio optimiser (backtracking)
static void menu_optimise() {
    std::cout << "Budget ($): ";
    std::string bs; std::getline(std::cin, bs);
    double budget = 10000; try { budget = std::stod(bs); } catch (...) {}

    // Build candidates from loaded stocks (exclude INDEX)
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

    std::cout << "Optimising over " << cands.size() << " candidates...\n";
    PortfolioOptimiser opt(cands, budget);
    auto result = opt.optimise();

    std::cout << "\n=== Optimal Portfolio ===\n";
    std::cout << "Total cost : $" << std::fixed << std::setprecision(2) << result.total_cost << "\n";
    std::cout << "Exp return : " << std::setprecision(5) << result.exp_return << "\n";
    std::cout << "Approx Sharpe: " << std::setprecision(3) << result.sharpe << "\n";
    std::cout << "Stocks selected:\n";
    for (int i = 0; i < result.tickers.size(); ++i)
        std::cout << "  " << result.tickers[i] << "  x" << result.shares[i] << "\n";
}

// 12. Sorting & search benchmarks
static void menu_benchmarks() {
    benchmark_sorting();
    benchmark_search();
}

// 13. BST vs AVL demo
static void menu_bst_avl() {
    std::cout << "\n=== BST vs AVL Tree Demo ===\n";
    std::cout << "Inserting tickers in SORTED (alphabetical) order...\n";

    // Collect all tickers sorted
    DynamicArray<std::string> tickers;
    g_tickerIdx.inorder([](const std::string& k, const int&) {
        // We'll re-insert them in order below
    });
    // Extract from AVL (which gives sorted order)
    g_tickerIdx.inorder([&](const std::string& k, const int&) {
        tickers.push_back(k);
    });

    BST<std::string,int>  demo_bst;
    AVLTree<std::string,int> demo_avl;

    std::cout << "Inserting " << tickers.size() << " tickers:\n";
    for (int i = 0; i < tickers.size(); ++i) {
        demo_bst.insert(tickers[i], i);
        demo_avl.insert(tickers[i], i);
        if (i < 5 || i == tickers.size()-1)
            std::cout << "  After \"" << tickers[i] << "\":"
                      << "  BST height=" << demo_bst.height()
                      << "  AVL height=" << demo_avl.height() << "\n";
    }
    std::cout << "\nFinal results:\n";
    std::cout << "  BST height : " << demo_bst.height()
              << "  (expected ≈ " << tickers.size() << " for sorted input)\n";
    std::cout << "  AVL height : " << demo_avl.height()
              << "  (expected ≈ log2(" << tickers.size() << ") = "
              << (int)(std::log2(tickers.size()+1)+1) << ")\n";
    std::cout << "\nSearch 'MSFT' — BST: "
              << (demo_bst.contains("MSFT") ? "found" : "not found")
              << "  AVL: "
              << (demo_avl.contains("MSFT") ? "found" : "not found") << "\n";
}

// 14. Save / Load portfolio
static void menu_save_load() {
    std::cout << "s = save, l = load: ";
    std::string c; std::getline(std::cin, c);
    if (c == "s") {
        std::cout << "Filename [portfolio.txt]: ";
        std::string fn; std::getline(std::cin, fn);
        if (fn.empty()) fn = "portfolio.txt";
        save_portfolio(g_portfolio, fn);
    } else {
        std::cout << "Filename [portfolio.txt]: ";
        std::string fn; std::getline(std::cin, fn);
        if (fn.empty()) fn = "portfolio.txt";
        load_portfolio(g_portfolio, fn, latest_price);
    }
}

// ─── Main ────────────────────────────────────────────────────────────────────
int main() {
    std::cout << "=== Quantitative Stock Portfolio & Risk Analyzer ===\n";
    std::cout << "Built for CS2003 | FAST-NUCES Islamabad | Nov 2026\n";
    std::cout << "Tip: Run 'python tools/generate_data.py' first if data/ is empty.\n";

    std::string line;
    while (true) {
        print_menu();
        if (!std::getline(std::cin, line)) break;
        int choice = -1;
        try { choice = std::stoi(line); } catch (...) {}

        if (!g_dataLoaded && choice > 1 && choice != 12 && choice != 0) {
            std::cout << "Please load data first (option 1).\n";
            continue;
        }

        switch (choice) {
            case 0:  std::cout << "Goodbye.\n"; return 0;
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
            default: std::cout << "Invalid choice.\n";
        }
    }
    return 0;
}
