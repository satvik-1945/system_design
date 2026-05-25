#pragma once
#include "vehicle.h"
#include <memory>

class PricingStrategy {
public:
    virtual ~PricingStrategy() = default;
    virtual double price(VehicleType type, int hours) const = 0;
    virtual const char* name() const = 0;
};

class HourlyPricing : public PricingStrategy {
public:
    double price(VehicleType type, int hours) const override;
    const char* name() const override { return "hourly"; }
};

class WeekendPricing : public PricingStrategy {
public:
    double price(VehicleType type, int hours) const override;
    const char* name() const override { return "weekend"; }
};

std::unique_ptr<PricingStrategy> makePricing(const std::string& key);
