#include "cash_register.h"
#include <iostream>

void CashRegister::deposit(int denom, int count) {
    denoms_[denom] += count;
}

void CashRegister::take(int denom, int count) {
    auto it = denoms_.find(denom);
    if (it != denoms_.end()) it->second -= count;
}

std::map<int, int> CashRegister::makeChange(int amount) const {
    std::map<int, int> plan;
    int remaining = amount;
    for (auto it = denoms_.rbegin(); it != denoms_.rend(); ++it) {
        int denom = it->first;
        int avail = it->second;
        int need  = remaining / denom;
        int use   = std::min(avail, need);
        if (use > 0) {
            plan[denom] = use;
            remaining -= use * denom;
        }
    }
    if (remaining != 0) return {};
    return plan;
}

void CashRegister::commitChange(const std::map<int, int>& plan) {
    for (const auto& [denom, count] : plan) {
        denoms_[denom] -= count;
    }
}

void CashRegister::print() const {
    std::cout << "  register:";
    for (const auto& [d, c] : denoms_) std::cout << " " << c << "x" << d;
    std::cout << '\n';
}
