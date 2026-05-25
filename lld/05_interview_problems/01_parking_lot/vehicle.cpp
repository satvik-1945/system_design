#include "vehicle.h"

std::string Vehicle::typeName() const {
    switch (type_) {
        case VehicleType::Bike:  return "Bike";
        case VehicleType::Car:   return "Car";
        case VehicleType::Truck: return "Truck";
    }
    return "?";
}
