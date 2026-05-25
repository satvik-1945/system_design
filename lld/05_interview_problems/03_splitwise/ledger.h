#pragma once
#include "expense.h"
#include <map>
#include <mutex>
#include <vector>

struct DebtEdge { User from; User to; double amount; };

class Ledger {
public:
    void applyExpense(const Expense& e);

    // Net balance: positive = others owe this user; negative = this user owes others.
    double netBalance(const User& u) const;

    // Pairwise: positive means `a` should pay `b` that amount.
    double pairwise(const User& a, const User& b) const;

    // Greedy debt simplification: returns minimal edges representing settlements.
    std::vector<DebtEdge> simplify() const;

    void print() const;

private:
    // balances_[from][to] = amount `from` still owes `to`.
    std::map<User, std::map<User, double>> balances_;
    mutable std::mutex                     mu_;
};
