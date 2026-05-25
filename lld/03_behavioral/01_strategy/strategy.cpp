// Strategy — parking-lot pricing strategies.
//
// Build:  g++ -std=c++17 -O2 -Wall strategy.cpp -o strategy && ./strategy

#include <iostream>
#include <map>
#include <memory>
#include <string>

class PricingStrategy {
public:
    virtual ~PricingStrategy() = default;
    virtual double price(double base, int hours) const = 0;
    virtual const char* name() const = 0;
};

class FlatPricing : public PricingStrategy {
public:
    double price(double base, int) const override { return base; }
    const char* name() const override { return "flat"; }
};

class HourlyPricing : public PricingStrategy {
public:
    double price(double base, int hrs) const override { return base * hrs; }
    const char* name() const override { return "hourly"; }
};

class WeekendPricing : public PricingStrategy {
public:
    double price(double base, int hrs) const override { return base * hrs * 1.5; }
    const char* name() const override { return "weekend"; }
};

class TieredPricing : public PricingStrategy {
public:
    // first 2 hours at base rate, hours 3-5 at 0.8x, beyond at 0.5x
    double price(double base, int hrs) const override {
        double total = 0;
        int remaining = hrs;
        int t1 = std::min(remaining, 2); total += t1 * base;          remaining -= t1;
        int t2 = std::min(remaining, 3); total += t2 * base * 0.8;    remaining -= t2;
        if (remaining > 0)               total += remaining * base * 0.5;
        return total;
    }
    const char* name() const override { return "tiered"; }
};

class PricingService {
    std::unique_ptr<PricingStrategy> strategy_;
public:
    explicit PricingService(std::unique_ptr<PricingStrategy> s) : strategy_(std::move(s)) {}
    void setStrategy(std::unique_ptr<PricingStrategy> s) { strategy_ = std::move(s); }
    double price(double base, int hours) const { return strategy_->price(base, hours); }
    const char* strategyName() const { return strategy_->name(); }
};

// Factory selects the strategy from a config string.
std::unique_ptr<PricingStrategy> makeStrategy(const std::string& key) {
    if (key == "flat")    return std::make_unique<FlatPricing>();
    if (key == "hourly")  return std::make_unique<HourlyPricing>();
    if (key == "weekend") return std::make_unique<WeekendPricing>();
    if (key == "tiered")  return std::make_unique<TieredPricing>();
    throw std::invalid_argument("unknown pricing key: " + key);
}

int main() {
    const double base = 10.0;
    const int    hrs  = 6;

    for (const std::string& k : {"flat", "hourly", "weekend", "tiered"}) {
        PricingService svc(makeStrategy(k));
        std::cout << svc.strategyName()
                  << ": $" << svc.price(base, hrs) << " for "
                  << hrs << " hours @ $" << base << "/hr\n";
    }

    // Swap strategy at runtime.
    PricingService svc(makeStrategy("flat"));
    std::cout << "\nbefore swap: " << svc.strategyName()
              << " -> $" << svc.price(base, hrs) << '\n';
    svc.setStrategy(makeStrategy("hourly"));
    std::cout << "after swap:  " << svc.strategyName()
              << " -> $" << svc.price(base, hrs) << '\n';
}
