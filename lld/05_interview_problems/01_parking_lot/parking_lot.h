#pragma once
#include "floor.h"
#include "pricing.h"
#include "ticket.h"
#include <memory>
#include <mutex>
#include <unordered_map>

class ParkingLot {
public:
    ParkingLot(int numFloors, std::unique_ptr<PricingStrategy> p);

    // Singleton-style accessor available via getInstance() OR construct directly.
    static ParkingLot& defaultInstance();

    Floor& floor(int idx) { return *floors_.at(static_cast<size_t>(idx)); }

    Ticket  parkVehicle(Vehicle& v);
    Receipt unparkVehicle(int ticketId, int hoursParked);

    void setPricing(std::unique_ptr<PricingStrategy> p);

    // For the demo display board.
    void printStatus() const;

private:
    std::vector<std::unique_ptr<Floor>>  floors_;
    std::unique_ptr<PricingStrategy>     pricing_;
    std::unordered_map<int, Ticket>      tickets_;     // ticketId -> Ticket
    int                                  nextTicket_ = 1;
    mutable std::mutex                   mu_;
};
