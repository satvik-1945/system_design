#include "parking_lot.h"
#include <iostream>
#include <stdexcept>

ParkingLot::ParkingLot(int numFloors, std::unique_ptr<PricingStrategy> p)
    : pricing_(std::move(p))
{
    for (int i = 0; i < numFloors; ++i) {
        floors_.push_back(std::make_unique<Floor>(i));
    }
}

ParkingLot& ParkingLot::defaultInstance() {
    static ParkingLot inst(0, std::make_unique<HourlyPricing>());
    return inst;
}

Ticket ParkingLot::parkVehicle(Vehicle& v) {
    std::lock_guard<std::mutex> lk(mu_);
    for (auto& fl : floors_) {
        ParkingSpot* spot = fl->findFreeSpotFor(v);
        if (!spot) continue;
        spot->park(&v);
        Ticket t{
            nextTicket_++,
            v.plate(),
            v.type(),
            fl->id(),
            spot->id(),
            std::chrono::system_clock::now()
        };
        tickets_[t.id] = t;
        std::cout << "  parked " << v.typeName() << " " << v.plate()
                  << " on floor " << fl->id() << " spot " << spot->id()
                  << " (ticket " << t.id << ")\n";
        return t;
    }
    throw std::runtime_error("lot full");
}

Receipt ParkingLot::unparkVehicle(int ticketId, int hoursParked) {
    std::lock_guard<std::mutex> lk(mu_);
    auto it = tickets_.find(ticketId);
    if (it == tickets_.end()) throw std::invalid_argument("unknown ticket");
    Ticket t = it->second;

    Floor& fl = *floors_.at(static_cast<size_t>(t.floorId));
    ParkingSpot* spot = fl.spotById(t.spotId);
    if (!spot) throw std::runtime_error("ticket references missing spot");
    spot->leave();

    double amt = pricing_->price(t.vehicleType, hoursParked);
    Receipt r{t, std::chrono::system_clock::now(), hoursParked, amt, pricing_->name()};
    tickets_.erase(it);
    std::cout << "  exit ticket " << t.id << " hours=" << hoursParked
              << " amount=$" << amt << " (" << pricing_->name() << ")\n";
    return r;
}

void ParkingLot::setPricing(std::unique_ptr<PricingStrategy> p) {
    std::lock_guard<std::mutex> lk(mu_);
    pricing_ = std::move(p);
}

void ParkingLot::printStatus() const {
    std::lock_guard<std::mutex> lk(mu_);
    std::cout << "  -- lot status --\n";
    for (const auto& fl : floors_) {
        auto c = fl->freeCountByType();
        std::cout << "  floor " << fl->id()
                  << ": small=" << c[SpotType::Small]
                  << " medium=" << c[SpotType::Medium]
                  << " large="  << c[SpotType::Large] << '\n';
    }
}
