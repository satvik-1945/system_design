#pragma once
#include "parking_spot.h"
#include <map>
#include <memory>
#include <vector>

class Floor {
public:
    explicit Floor(int id) : id_(id) {}

    int id() const { return id_; }

    void addSpot(std::unique_ptr<ParkingSpot> spot) {
        spots_.push_back(std::move(spot));
    }

    ParkingSpot* findFreeSpotFor(const Vehicle& v) const;
    ParkingSpot* spotById(int spotId);

    std::map<SpotType, int> freeCountByType() const;

private:
    int                                       id_;
    std::vector<std::unique_ptr<ParkingSpot>> spots_;
};
