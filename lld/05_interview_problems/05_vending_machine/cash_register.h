#pragma once
#include <map>

class CashRegister {
public:
    void deposit(int denom, int count);
    void take(int denom, int count = 1);

    // Returns greedy-change map, or empty map if exact change isn't possible.
    std::map<int, int> makeChange(int amount) const;

    // Removes the change from inventory (call after a successful makeChange).
    void commitChange(const std::map<int, int>& plan);

    void print() const;

private:
    std::map<int, int> denoms_;     // denom -> count
};
