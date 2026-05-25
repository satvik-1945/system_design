#pragma once
#include "vehicle.h"
#include <chrono>
#include <string>

struct Ticket {
    int                                   id;
    std::string                           plate;
    VehicleType                           vehicleType;
    int                                   floorId;
    int                                   spotId;
    std::chrono::system_clock::time_point parkedAt;
};

struct Receipt {
    Ticket ticket;
    std::chrono::system_clock::time_point exitedAt;
    int    hours;
    double amount;
    std::string pricingName;
};
