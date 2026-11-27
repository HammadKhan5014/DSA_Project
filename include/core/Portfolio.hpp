#pragma once
#include "../ds/AVLTree.hpp"
#include "../ds/DoublyLinkedList.hpp"
#include "../ds/Stack.hpp"
#include "../ds/CircularQueue.hpp"
#include "Transaction.hpp"
#include <string>
#include <iostream>
#include <iomanip>

class Portfolio {
    AVLTree<std::string, int>      holdings_;   // ticker -> shares owned
    DoublyLinkedList<Transaction>  history_;    // all executed transactions
    Stack<Transaction>             undo_stack_; // for undo
    Stack<Transaction>             redo_stack_; // for redo
    CircularQueue<Transaction>     pending_;    // pending orders queue (cap=50)
    double                         cash_;       // available cash

public:
    explicit Portfolio(double initial_cash = 100000.0)
        : pending_(50), cash_(initial_cash) {}

    double cash() const { return cash_; }

    // Queue an order
    void queue_order(const Transaction& tx) {
        if (!pending_.is_full()) pending_.enqueue(tx);
        else std::cout << "[Portfolio] Order queue full — order rejected.\n";
    }

    // Process all pending orders, return count executed
    int process_pending(const std::function<double(const std::string&)>& price_fn) {
        int count = 0;
        while (!pending_.is_empty()) {
            Transaction tx = pending_.dequeue();
            tx.price_each = price_fn(tx.ticker);
            if (tx.price_each <= 0) {
                std::cout << "  [Skip] Unknown ticker: " << tx.ticker << "\n";
                continue;
            }
            execute(tx);
            ++count;
        }
        return count;
    }

    // Execute immediately
    void execute(const Transaction& tx) {
        if (tx.type == TxType::BUY) {
            double cost = tx.total();
            if (cost > cash_) {
                std::cout << "  [Reject] Insufficient funds for " << tx.ticker << "\n";
                return;
            }
            cash_ -= cost;
            auto* node = holdings_.search(tx.ticker);
            if (node) node->val += tx.shares;
            else      holdings_.insert(tx.ticker, tx.shares);
        } else {
            auto* node = holdings_.search(tx.ticker);
            int owned = node ? node->val : 0;
            if (tx.shares > owned) {
                std::cout << "  [Reject] Not enough shares of " << tx.ticker << "\n";
                return;
            }
            cash_ += tx.total();
            node->val -= tx.shares;
            if (node->val == 0) holdings_.remove(tx.ticker);
        }
        history_.push_back(tx);
        undo_stack_.push(tx);
        redo_stack_.clear();
        std::cout << "  [OK] " << tx.type_str() << " " << tx.shares
                  << " x " << tx.ticker << " @ $"
                  << std::fixed << std::setprecision(2) << tx.price_each << "\n";
    }

    bool undo() {
        if (undo_stack_.empty()) return false;
        Transaction tx = undo_stack_.top(); undo_stack_.pop();
        // Reverse the transaction
        Transaction rev = tx;
        rev.type = (tx.type == TxType::BUY) ? TxType::SELL : TxType::BUY;
        if (rev.type == TxType::BUY) {
            cash_ -= rev.total();
            auto* node = holdings_.search(rev.ticker);
            if (node) node->val += rev.shares;
            else      holdings_.insert(rev.ticker, rev.shares);
        } else {
            cash_ += rev.total();
            auto* node = holdings_.search(rev.ticker);
            if (node) { node->val -= rev.shares; if (node->val==0) holdings_.remove(rev.ticker); }
        }
        redo_stack_.push(tx);
        // Remove last entry from history
        if (!history_.empty()) history_.pop_back();
        std::cout << "  [Undo] Reversed " << tx.type_str() << " " << tx.shares
                  << " x " << tx.ticker << "\n";
        return true;
    }

    bool redo() {
        if (redo_stack_.empty()) return false;
        Transaction tx = redo_stack_.top(); redo_stack_.pop();
        execute(tx);
        return true;
    }

    void print_holdings() const {
        std::cout << "\n--- Holdings ---\n";
        holdings_.inorder([](const std::string& t, const int& s) {
            std::cout << "  " << std::left << std::setw(10) << t
                      << " : " << s << " shares\n";
        });
        if (holdings_.empty()) std::cout << "  (empty)\n";
        std::cout << "  Cash: $" << std::fixed << std::setprecision(2) << cash_ << "\n";
    }

    void print_history() const {
        std::cout << "\n--- Transaction History (" << history_.size() << " records) ---\n";
        auto* n = history_.head();
        int i = 1;
        while (n) {
            const auto& tx = n->data;
            std::cout << "  " << std::setw(3) << i++ << ". "
                      << std::left << std::setw(5) << tx.type_str()
                      << std::setw(8) << tx.ticker
                      << std::setw(6) << tx.shares << " shares @ $"
                      << std::fixed << std::setprecision(2) << tx.price_each
                      << " (" << tx.date << ")\n";
            n = n->next;
        }
        if (history_.empty()) std::cout << "  (no transactions)\n";
    }

    // Traverse history in reverse (using doubly linked list)
    void print_history_reverse() const {
        std::cout << "\n--- History (newest first) ---\n";
        auto* n = history_.tail();
        int i = history_.size();
        while (n) {
            const auto& tx = n->data;
            std::cout << "  " << std::setw(3) << i-- << ". "
                      << std::left << std::setw(5) << tx.type_str()
                      << std::setw(8) << tx.ticker << "\n";
            n = n->prev;
        }
    }

    const AVLTree<std::string,int>& holdings() const { return holdings_; }
    const DoublyLinkedList<Transaction>& history() const { return history_; }
    int pending_count() const { return pending_.size(); }

    // Portfolio value given a price lookup function
    double value(const std::function<double(const std::string&)>& price_fn) const {
        double v = cash_;
        holdings_.inorder([&](const std::string& t, const int& s) {
            v += s * price_fn(t);
        });
        return v;
    }
};
