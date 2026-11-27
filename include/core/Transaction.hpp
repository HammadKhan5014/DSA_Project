#pragma once
#include <string>

enum class TxType { BUY, SELL };

struct Transaction {
    TxType      type;
    std::string ticker;
    int         shares      = 0;
    double      price_each  = 0.0;  // price per share at time of transaction
    std::string date;               // YYYY-MM-DD

    double total() const { return shares * price_each; }
    std::string type_str() const { return type == TxType::BUY ? "BUY" : "SELL"; }
};
