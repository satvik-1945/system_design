#include "dispenser.h"

Dispense LargestFirstStrategy::pick(int amount, const Inventory& inv) const {
    Dispense out;
    int remaining = amount;
    // std::map iterates ascending by default. We want largest-first.
    for (auto it = inv.rbegin(); it != inv.rend(); ++it) {
        int denom = it->first;
        int avail = it->second;
        int need  = remaining / denom;
        int use   = std::min(avail, need);
        if (use > 0) {
            out[denom] = use;
            remaining -= use * denom;
        }
        if (remaining == 0) break;
    }
    if (remaining != 0) return {};        // can't make exact change
    return out;
}

CashDispenser::CashDispenser(std::unique_ptr<DispenseStrategy> s)
    : strategy_(std::move(s)) {}

bool CashDispenser::canDispense(int amount) const {
    return !strategy_->pick(amount, inventory_).empty();
}

Dispense CashDispenser::dispense(int amount) {
    Dispense plan = strategy_->pick(amount, inventory_);
    if (plan.empty()) return {};
    for (const auto& [denom, count] : plan) {
        inventory_[denom] -= count;
    }
    return plan;
}
