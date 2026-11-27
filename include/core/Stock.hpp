#pragma once
#include "../ds/DynamicArray.hpp"
#include <string>
#include <cmath>

struct OHLCV {
    double open, high, low, close;
    long long volume;
};

class Stock {
public:
    std::string            ticker;
    std::string            sector;
    DynamicArray<std::string> dates;
    DynamicArray<OHLCV>    bars;        // raw price bars
    DynamicArray<double>   closes;      // extracted for fast access
    DynamicArray<double>   log_returns; // computed after loading

    Stock() = default;
    explicit Stock(const std::string& t, const std::string& s = "")
        : ticker(t), sector(s) {}

    // Compute log returns from closes; called once after all bars are loaded
    void compute_returns() {
        log_returns.clear();
        for (int i = 1; i < closes.size(); ++i) {
            double r = (closes[i] > 0 && closes[i-1] > 0)
                       ? std::log(closes[i] / closes[i-1])
                       : 0.0;
            log_returns.push_back(r);
        }
    }

    int num_days() const { return closes.size(); }

    // Latest close price
    double last_price() const {
        return closes.empty() ? 0.0 : closes[closes.size()-1];
    }
};
