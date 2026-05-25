// OCP — Open/Closed Principle
//
// Build:  g++ -std=c++17 -O2 -Wall ocp_example.cpp -o ocp && ./ocp
//
// Adding a new discount tier should not require editing existing classes.
// We use polymorphism (the Strategy pattern) to keep DiscountCalculator
// closed for modification but open for extension.

#include <iostream>
#include <memory>
#include <vector>

class DiscountStrategy {
public:
    virtual ~DiscountStrategy() = default;
    virtual double apply(double amount) const = 0;
    virtual const char* name() const = 0;
};

class RegularDiscount : public DiscountStrategy {
public:
    double apply(double a) const override { return a; }
    const char* name() const override     { return "regular"; }
};

class PremiumDiscount : public DiscountStrategy {
public:
    double apply(double a) const override { return a * 0.90; }
    const char* name() const override     { return "premium (10%)"; }
};

class VipDiscount : public DiscountStrategy {
public:
    double apply(double a) const override { return a * 0.80; }
    const char* name() const override     { return "vip (20%)"; }
};

// Adding a new tier means writing one new class. No existing class changes.
class PlatinumDiscount : public DiscountStrategy {
public:
    double apply(double a) const override { return a * 0.70; }
    const char* name() const override     { return "platinum (30%)"; }
};

class Checkout {
public:
    double finalPrice(double amount, const DiscountStrategy& d) const {
        return d.apply(amount);
    }
};

int main() {
    Checkout co;
    double cartTotal = 1000.0;

    std::vector<std::unique_ptr<DiscountStrategy>> tiers;
    tiers.emplace_back(std::make_unique<RegularDiscount>());
    tiers.emplace_back(std::make_unique<PremiumDiscount>());
    tiers.emplace_back(std::make_unique<VipDiscount>());
    tiers.emplace_back(std::make_unique<PlatinumDiscount>());

    for (const auto& d : tiers) {
        std::cout << d->name() << ": " << co.finalPrice(cartTotal, *d) << '\n';
    }
}
