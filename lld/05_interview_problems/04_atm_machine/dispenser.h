#pragma once
#include <map>
#include <memory>

using Inventory = std::map<int, int>;        // denomination -> count, descending
using Dispense  = std::map<int, int>;        // denomination -> count

class DispenseStrategy {
public:
    virtual ~DispenseStrategy() = default;
    // Returns count map summing to amount, or empty if impossible.
    virtual Dispense pick(int amount, const Inventory& inv) const = 0;
};

class LargestFirstStrategy : public DispenseStrategy {
public:
    Dispense pick(int amount, const Inventory& inv) const override;
};

class CashDispenser {
public:
    explicit CashDispenser(std::unique_ptr<DispenseStrategy> s);

    void setInventory(const Inventory& inv) { inventory_ = inv; }
    const Inventory& inventory() const { return inventory_; }

    bool canDispense(int amount) const;
    Dispense dispense(int amount);   // mutates inventory on success

private:
    Inventory                          inventory_;       // descending order
    std::unique_ptr<DispenseStrategy>  strategy_;
};
