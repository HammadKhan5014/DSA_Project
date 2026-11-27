#pragma once
#include "../core/Stock.hpp"
#include "../ds/DynamicArray.hpp"
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;

// Sector assignment by ticker prefix / known lists
inline std::string guess_sector(const std::string& t) {
    // Tech
    for (auto& s : {"AAPL","MSFT","GOOGL","META","NVDA","TSLA"})
        if (t == s) return "TECH";
    for (auto& s : {"JPM","GS","BAC","WFC","C"})
        if (t == s) return "FIN";
    for (auto& s : {"JNJ","PFE","UNH","MRK","ABT"})
        if (t == s) return "HLTH";
    for (auto& s : {"XOM","CVX","COP","SLB"})
        if (t == s) return "ENRG";
    return "OTHER";
}

// Parse one CSV file into a Stock object.
// Expected header: Date,Open,High,Low,Close,Volume
// Returns false and prints error on failure.
inline bool load_stock_csv(const std::string& filepath, Stock& out) {
    std::ifstream f(filepath);
    if (!f.is_open()) {
        std::cerr << "Cannot open: " << filepath << "\n";
        return false;
    }
    std::string line;
    if (!std::getline(f, line)) return false; // skip header

    while (std::getline(f, line)) {
        // Strip \r (Windows CRLF in CSV)
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        std::istringstream ss(line);
        std::string tok;
        DynamicArray<std::string> cols;
        while (std::getline(ss, tok, ',')) cols.push_back(tok);
        if (cols.size() < 6) continue;
        OHLCV bar;
        try {
            bar.open   = std::stod(cols[1]);
            bar.high   = std::stod(cols[2]);
            bar.low    = std::stod(cols[3]);
            bar.close  = std::stod(cols[4]);
            bar.volume = std::stoll(cols[5]);
        } catch (...) { continue; }
        out.dates.push_back(cols[0]);
        out.bars.push_back(bar);
        out.closes.push_back(bar.close);
    }
    out.compute_returns();
    return !out.dates.empty();
}

// Load all CSVs from a directory; file stem becomes ticker name.
inline DynamicArray<Stock> load_all_stocks(const std::string& data_dir) {
    DynamicArray<Stock> stocks;
    for (auto& entry : fs::directory_iterator(data_dir)) {
        if (entry.path().extension() != ".csv") continue;
        std::string ticker = entry.path().stem().string();
        Stock s(ticker, guess_sector(ticker));
        if (load_stock_csv(entry.path().string(), s)) {
            stocks.push_back(s);
        }
    }
    return stocks;
}
