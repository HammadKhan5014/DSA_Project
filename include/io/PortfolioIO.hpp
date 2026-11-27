#pragma once
#include "../core/Portfolio.hpp"
#include <fstream>
#include <sstream>
#include <iostream>

// Save portfolio to a simple text file
inline bool save_portfolio(const Portfolio& p, const std::string& path) {
    std::ofstream f(path);
    if (!f) { std::cerr << "Cannot write: " << path << "\n"; return false; }
    f << "CASH " << p.cash() << "\n";
    // Write history
    auto* n = p.history().head();
    while (n) {
        const auto& tx = n->data;
        f << tx.type_str() << " " << tx.ticker << " "
          << tx.shares    << " " << tx.price_each << " " << tx.date << "\n";
        n = n->next;
    }
    std::cout << "Portfolio saved to " << path << "\n";
    return true;
}

// Load portfolio (re-executes transactions to rebuild state)
inline bool load_portfolio(Portfolio& p,
                            const std::string& path,
                            const std::function<double(const std::string&)>& priceFn) {
    std::ifstream f(path);
    if (!f) { std::cerr << "Cannot read: " << path << "\n"; return false; }
    std::string line;
    while (std::getline(f, line)) {
        if (line.empty()) continue;
        std::istringstream ss(line);
        std::string tok; ss >> tok;
        if (tok == "CASH") { double c; ss >> c; /* handled by re-execute */ continue; }
        Transaction tx;
        tx.type = (tok == "BUY") ? TxType::BUY : TxType::SELL;
        ss >> tx.ticker >> tx.shares >> tx.price_each >> tx.date;
        p.execute(tx);
    }
    std::cout << "Portfolio loaded from " << path << "\n";
    return true;
}
