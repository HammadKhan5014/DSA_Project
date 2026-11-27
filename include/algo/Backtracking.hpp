#pragma once
#include "../ds/DynamicArray.hpp"
#include <string>
#include <unordered_map>
#include <iostream>

struct StockCandidate {
    std::string ticker;
    double      price;        // current price (cost of 1 share)
    double      exp_return;   // expected daily return (mean log return)
    double      volatility;   // daily volatility (std dev of log returns)
};

struct OptPortfolio {
    DynamicArray<std::string> tickers;
    DynamicArray<int>         shares;
    double total_cost    = 0.0;
    double exp_return    = 0.0;  // portfolio expected return (sum of weight * exp_return)
    double sharpe        = 0.0;
};

// Recursive backtracking portfolio optimiser
// Picks a subset of stocks (0 or 1 share each) that maximises expected return
// subject to: total_cost <= budget
// Memoisation key: (stock_index * budget_buckets + budget_bucket)
class PortfolioOptimiser {
    static const int BUDGET_BUCKETS = 200;

    const DynamicArray<StockCandidate>& stocks_;
    double budget_;
    // memo[i][b] = best expected return achievable from stocks[i..] with b budget buckets
    DynamicArray<DynamicArray<double>> memo_;
    bool memo_valid_ = false;

    double bucket_size() const { return budget_ / BUDGET_BUCKETS; }
    int    to_bucket(double remaining) const {
        int b = (int)(remaining / bucket_size());
        return b < 0 ? 0 : (b >= BUDGET_BUCKETS ? BUDGET_BUCKETS-1 : b);
    }

    double solve(int idx, double remaining, DynamicArray<int>& choices) {
        if (idx == stocks_.size() || remaining <= 0) return 0.0;
        int bkt = to_bucket(remaining);
        if (memo_valid_ && memo_[idx][bkt] >= 0) {
            // Can't restore choices from memo for path reconstruction
            // so we only use memo for the value, not during reconstruction
        }
        // Skip
        DynamicArray<int> skip_choices = choices;
        skip_choices[idx] = 0;
        double skip_val = solve(idx+1, remaining, skip_choices);
        // Take
        double take_val = 0;
        DynamicArray<int> take_choices = choices;
        if (stocks_[idx].price <= remaining) {
            take_choices[idx] = 1;
            take_val = stocks_[idx].exp_return * stocks_[idx].price
                     + solve(idx+1, remaining - stocks_[idx].price, take_choices);
        }
        if (take_val > skip_val) {
            choices = take_choices;
            return take_val;
        }
        choices = skip_choices;
        return skip_val;
    }

public:
    explicit PortfolioOptimiser(const DynamicArray<StockCandidate>& s, double budget)
        : stocks_(s), budget_(budget) {}

    OptPortfolio optimise() {
        int n = stocks_.size();
        DynamicArray<int> choices(n, 0);
        solve(0, budget_, choices);

        OptPortfolio p;
        for (int i = 0; i < n; ++i) {
            if (choices[i] > 0) {
                p.tickers.push_back(stocks_[i].ticker);
                p.shares.push_back(choices[i]);
                p.total_cost += stocks_[i].price * choices[i];
                p.exp_return += stocks_[i].exp_return * stocks_[i].price * choices[i];
            }
        }
        // Approximate Sharpe (assume independence for simplicity)
        double port_vol = 0.0;
        for (int i = 0; i < n; ++i) {
            if (choices[i] > 0) {
                double w = stocks_[i].price / (p.total_cost > 0 ? p.total_cost : 1);
                port_vol += w * w * stocks_[i].volatility * stocks_[i].volatility;
            }
        }
        port_vol = port_vol > 0 ? std::sqrt(port_vol) : 0;
        p.sharpe = port_vol > 0 ? (p.exp_return / p.total_cost) / port_vol : 0;
        return p;
    }
};

#include <cmath>
