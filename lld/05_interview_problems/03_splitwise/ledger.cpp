#include "ledger.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>

static constexpr double EPS = 1e-2;   // cents

void Ledger::applyExpense(const Expense& e) {
    std::lock_guard<std::mutex> lk(mu_);
    for (const auto& [borrower, owed] : e.shares) {
        if (borrower == e.paidBy) continue;
        // Net out reverse-direction debt first.
        double existing = balances_[e.paidBy][borrower];   // borrower owes payer reverse?
        if (existing > 0) {
            double offset = std::min(existing, owed);
            balances_[e.paidBy][borrower] -= offset;
            double remainder = owed - offset;
            if (remainder > EPS) balances_[borrower][e.paidBy] += remainder;
        } else {
            balances_[borrower][e.paidBy] += owed;
        }
    }
}

double Ledger::netBalance(const User& u) const {
    std::lock_guard<std::mutex> lk(mu_);
    double net = 0;
    auto it = balances_.find(u);
    if (it != balances_.end()) {
        for (const auto& [_, amt] : it->second) net -= amt;
    }
    for (const auto& [from, m] : balances_) {
        auto j = m.find(u);
        if (j != m.end()) net += j->second;
    }
    return net;
}

double Ledger::pairwise(const User& a, const User& b) const {
    std::lock_guard<std::mutex> lk(mu_);
    double aOwesB = 0, bOwesA = 0;
    auto it1 = balances_.find(a); if (it1 != balances_.end()) {
        auto j = it1->second.find(b); if (j != it1->second.end()) aOwesB = j->second;
    }
    auto it2 = balances_.find(b); if (it2 != balances_.end()) {
        auto j = it2->second.find(a); if (j != it2->second.end()) bOwesA = j->second;
    }
    return aOwesB - bOwesA;
}

std::vector<DebtEdge> Ledger::simplify() const {
    std::lock_guard<std::mutex> lk(mu_);
    // Compute net per user without locking helper.
    std::map<User, double> net;
    for (const auto& [from, m] : balances_) {
        for (const auto& [to, amt] : m) {
            net[from] -= amt;
            net[to]   += amt;
        }
    }

    // Greedy: repeatedly pair max creditor with max debtor.
    std::vector<DebtEdge> edges;
    while (true) {
        auto maxIt = std::max_element(net.begin(), net.end(),
            [](auto& a, auto& b){ return a.second < b.second; });
        auto minIt = std::min_element(net.begin(), net.end(),
            [](auto& a, auto& b){ return a.second < b.second; });
        if (maxIt == net.end() || minIt == net.end()) break;
        if (maxIt->second < EPS || minIt->second > -EPS) break;

        double pay = std::min(maxIt->second, -minIt->second);
        edges.push_back({minIt->first, maxIt->first, pay});
        maxIt->second -= pay;
        minIt->second += pay;
    }
    return edges;
}

void Ledger::print() const {
    std::lock_guard<std::mutex> lk(mu_);
    for (const auto& [from, m] : balances_) {
        for (const auto& [to, amt] : m) {
            if (amt > EPS) {
                std::cout << "  " << from.name << " owes " << to.name
                          << " $" << amt << '\n';
            }
        }
    }
}
