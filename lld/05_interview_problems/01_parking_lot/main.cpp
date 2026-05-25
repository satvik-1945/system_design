// Driver demonstrating the Parking Lot LLD design.
#include "parking_lot.h"
#include <iostream>
#include <memory>

int main() {
    ParkingLot lot(2, std::make_unique<HourlyPricing>());

    // Floor 0: 2 small, 2 medium, 1 large
    {
        auto& f = lot.floor(0);
        f.addSpot(std::make_unique<ParkingSpot>(101, SpotType::Small));
        f.addSpot(std::make_unique<ParkingSpot>(102, SpotType::Small));
        f.addSpot(std::make_unique<ParkingSpot>(103, SpotType::Medium));
        f.addSpot(std::make_unique<ParkingSpot>(104, SpotType::Medium));
        f.addSpot(std::make_unique<ParkingSpot>(105, SpotType::Large));
    }
    // Floor 1: 1 medium, 1 large
    {
        auto& f = lot.floor(1);
        f.addSpot(std::make_unique<ParkingSpot>(201, SpotType::Medium));
        f.addSpot(std::make_unique<ParkingSpot>(202, SpotType::Large));
    }

    lot.printStatus();

    Bike  b1("BIKE-1");
    Car   c1("CAR-1");
    Truck t1("TRUCK-1");

    auto tb = lot.parkVehicle(b1);
    auto tc = lot.parkVehicle(c1);
    auto tt = lot.parkVehicle(t1);

    lot.printStatus();

    // Exit after some hours.
    lot.unparkVehicle(tb.id, 2);
    lot.unparkVehicle(tc.id, 4);

    // Switch pricing strategy mid-day.
    lot.setPricing(std::make_unique<WeekendPricing>());
    lot.unparkVehicle(tt.id, 3);

    lot.printStatus();
}
