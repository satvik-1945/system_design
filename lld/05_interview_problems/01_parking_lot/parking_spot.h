#pragma once
#include "vehicle.h"

enum class SpotType { Small, Medium, Large };

class ParkingSpot {
public:
    ParkingSpot(int id, SpotType t) : id_(id), type_(t) {}
    virtual ~ParkingSpot() = default;

    int      id()        const { return id_; }
    SpotType type()      const { return type_; }
    bool     isFree()    const { return occupiedBy_ == nullptr; }
    Vehicle* occupant()  const { return occupiedBy_; }

    bool canFit(const Vehicle& v) const;
    void park(Vehicle* v);
    void leave();

private:
    int      id_;
    SpotType type_;
    Vehicle* occupiedBy_ = nullptr;     // not owning
};
