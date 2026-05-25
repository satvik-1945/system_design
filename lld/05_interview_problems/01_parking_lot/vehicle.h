#pragma once
#include <string>

enum class VehicleType { Bike, Car, Truck };

class Vehicle {
public:
    Vehicle(std::string plate, VehicleType t) : plate_(std::move(plate)), type_(t) {}
    virtual ~Vehicle() = default;

    const std::string& plate() const { return plate_; }
    VehicleType        type()  const { return type_;  }
    std::string        typeName() const;

private:
    std::string plate_;
    VehicleType type_;
};

class Bike  : public Vehicle { public: explicit Bike (std::string p)  : Vehicle(std::move(p), VehicleType::Bike)  {} };
class Car   : public Vehicle { public: explicit Car  (std::string p)  : Vehicle(std::move(p), VehicleType::Car)   {} };
class Truck : public Vehicle { public: explicit Truck(std::string p)  : Vehicle(std::move(p), VehicleType::Truck) {} };
