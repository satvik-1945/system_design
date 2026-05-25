#include "parking_spot.h"
#include <stdexcept>

// Bike fits Small/Medium/Large; Car fits Medium/Large; Truck fits Large only.
bool ParkingSpot::canFit(const Vehicle& v) const {
    if (!isFree()) return false;
    switch (v.type()) {
        case VehicleType::Bike:  return true;
        case VehicleType::Car:   return type_ == SpotType::Medium || type_ == SpotType::Large;
        case VehicleType::Truck: return type_ == SpotType::Large;
    }
    return false;
}

void ParkingSpot::park(Vehicle* v) {
    if (!isFree()) throw std::runtime_error("spot already occupied");
    occupiedBy_ = v;
}

void ParkingSpot::leave() {
    occupiedBy_ = nullptr;
}
