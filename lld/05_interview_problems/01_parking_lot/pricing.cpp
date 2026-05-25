#include "pricing.h"
#include <stdexcept>

namespace {
    double rateFor(VehicleType t) {
        switch (t) {
            case VehicleType::Bike:  return 10.0;
            case VehicleType::Car:   return 30.0;
            case VehicleType::Truck: return 60.0;
        }
        return 0.0;
    }
}

double HourlyPricing::price(VehicleType type, int hours) const {
    if (hours < 1) hours = 1;
    return rateFor(type) * hours;
}

double WeekendPricing::price(VehicleType type, int hours) const {
    if (hours < 1) hours = 1;
    return rateFor(type) * hours * 1.5;
}

std::unique_ptr<PricingStrategy> makePricing(const std::string& key) {
    if (key == "hourly")  return std::make_unique<HourlyPricing>();
    if (key == "weekend") return std::make_unique<WeekendPricing>();
    throw std::invalid_argument("unknown pricing: " + key);
}
