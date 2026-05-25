#include "application.h"
#include <iostream>
#include <stdexcept>

void Application::addUser(const User& u) {
    users_[u.id] = u;
}

Expense Application::addExpense(const std::string& payerId,
                                double total,
                                const std::vector<std::string>& participantIds,
                                const std::vector<double>& shares,
                                const SplitStrategy& strategy,
                                const std::string& description)
{
    auto pit = users_.find(payerId);
    if (pit == users_.end()) throw std::invalid_argument("unknown payer");

    std::vector<User> participants;
    participants.reserve(participantIds.size());
    for (const auto& id : participantIds) {
        auto it = users_.find(id);
        if (it == users_.end()) throw std::invalid_argument("unknown participant " + id);
        participants.push_back(it->second);
    }

    Expense e;
    e.id          = nextExpenseId_++;
    e.paidBy      = pit->second;
    e.total       = total;
    e.shares      = strategy.compute(total, participants, shares);
    e.description = description;

    ledger_.applyExpense(e);
    std::cout << "  expense #" << e.id << " (" << strategy.name() << ") '"
              << description << "' paidBy=" << e.paidBy.name
              << " total=$" << total << '\n';
    for (const auto& [u, amt] : e.shares) {
        std::cout << "    " << u.name << " owes $" << amt << '\n';
    }
    return e;
}

void Application::showAllBalances() const {
    std::cout << "  -- balances --\n";
    ledger_.print();
}

void Application::showUserNet(const std::string& userId) const {
    auto it = users_.find(userId);
    if (it == users_.end()) { std::cout << "  unknown user\n"; return; }
    double n = ledger_.netBalance(it->second);
    std::cout << "  net(" << it->second.name << ") = " << n
              << (n >= 0 ? " (others owe them)" : " (they owe others)") << '\n';
}

void Application::showPairwise(const std::string& aId, const std::string& bId) const {
    auto a = users_.find(aId), b = users_.find(bId);
    if (a == users_.end() || b == users_.end()) { std::cout << "  unknown user\n"; return; }
    double v = ledger_.pairwise(a->second, b->second);
    if (v > 0)       std::cout << "  " << a->second.name << " owes " << b->second.name << " $" << v << '\n';
    else if (v < 0)  std::cout << "  " << b->second.name << " owes " << a->second.name << " $" << -v << '\n';
    else             std::cout << "  " << a->second.name << " and " << b->second.name << " are settled\n";
}

void Application::showSimplified() const {
    std::cout << "  -- simplified settlements --\n";
    auto edges = ledger_.simplify();
    if (edges.empty()) { std::cout << "  (already settled)\n"; return; }
    for (const auto& e : edges) {
        std::cout << "  " << e.from.name << " -> " << e.to.name << " $" << e.amount << '\n';
    }
}
