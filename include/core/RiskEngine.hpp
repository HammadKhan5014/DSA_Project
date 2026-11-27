#pragma once
#include "../ds/DynamicArray.hpp"
#include "../algo/Sorting.hpp"
#include <cmath>
#include <string>

// All functions operate on DynamicArray<double> of log returns (or prices for drawdown)
// Annualisation factor: 252 trading days

namespace RiskEngine {

inline double mean(const DynamicArray<double>& r) {
    if (r.empty()) return 0.0;
    double s = 0.0;
    for (int i = 0; i < r.size(); ++i) s += r[i];
    return s / r.size();
}

inline double variance(const DynamicArray<double>& r) {
    if (r.size() < 2) return 0.0;
    double m = mean(r), s = 0.0;
    for (int i = 0; i < r.size(); ++i) s += (r[i]-m)*(r[i]-m);
    return s / (r.size()-1);
}

inline double volatility_annual(const DynamicArray<double>& r) {
    return std::sqrt(variance(r) * 252.0);
}

inline double sharpe(const DynamicArray<double>& r, double rf_daily = 0.0) {
    double m = mean(r) - rf_daily;
    double vol = std::sqrt(variance(r));
    return vol > 1e-12 ? (m / vol) * std::sqrt(252.0) : 0.0;
}

inline double beta(const DynamicArray<double>& stock_r,
                   const DynamicArray<double>& mkt_r) {
    int n = stock_r.size() < mkt_r.size() ? stock_r.size() : mkt_r.size();
    if (n < 2) return 0.0;
    double ms = mean(stock_r), mm = mean(mkt_r), cov = 0.0, var = 0.0;
    for (int i = 0; i < n; ++i) {
        cov += (stock_r[i]-ms)*(mkt_r[i]-mm);
        var += (mkt_r[i]-mm)*(mkt_r[i]-mm);
    }
    return var > 1e-12 ? cov / var : 0.0;
}

inline double correlation(const DynamicArray<double>& a,
                           const DynamicArray<double>& b) {
    int n = a.size() < b.size() ? a.size() : b.size();
    if (n < 2) return 0.0;
    double ma = mean(a), mb = mean(b), cov = 0.0, va = 0.0, vb = 0.0;
    for (int i = 0; i < n; ++i) {
        cov += (a[i]-ma)*(b[i]-mb);
        va  += (a[i]-ma)*(a[i]-ma);
        vb  += (b[i]-mb)*(b[i]-mb);
    }
    double denom = std::sqrt(va * vb);
    return denom > 1e-12 ? cov / denom : 0.0;
}

// Historical VaR at given confidence (e.g. 0.95 → 5th percentile loss)
// Returns positive number representing the loss
inline double historical_var(const DynamicArray<double>& r, double confidence = 0.95) {
    if (r.empty()) return 0.0;
    DynamicArray<double> sorted = r;
    merge_sort(sorted); // our own merge sort
    int idx = (int)((1.0 - confidence) * sorted.size());
    if (idx >= sorted.size()) idx = sorted.size()-1;
    return -sorted[idx]; // sorted[idx] is negative (loss), flip sign
}

// Conditional VaR (Expected Shortfall) — average of losses beyond VaR
inline double cvar(const DynamicArray<double>& r, double confidence = 0.95) {
    if (r.empty()) return 0.0;
    DynamicArray<double> sorted = r;
    merge_sort(sorted);
    int cut = (int)((1.0 - confidence) * sorted.size());
    if (cut == 0) cut = 1;
    double s = 0.0;
    for (int i = 0; i < cut; ++i) s += sorted[i];
    return -(s / cut);
}

// Maximum drawdown on a price (or cumulative return) series
// Returns the peak-to-trough decline as a fraction
inline double max_drawdown(const DynamicArray<double>& prices) {
    if (prices.size() < 2) return 0.0;
    double peak = prices[0], mdd = 0.0;
    for (int i = 1; i < prices.size(); ++i) {
        if (prices[i] > peak) peak = prices[i];
        double dd = (peak - prices[i]) / peak;
        if (dd > mdd) mdd = dd;
    }
    return mdd;
}

} // namespace RiskEngine
