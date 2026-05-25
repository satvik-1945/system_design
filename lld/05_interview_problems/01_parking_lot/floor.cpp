#include "floor.h"

ParkingSpot* Floor::findFreeSpotFor(const Vehicle& v) const {
    for (const auto& s : spots_) {
        if (s->canFit(v)) return s.get();
    }
    return nullptr;
}

ParkingSpot* Floor::spotById(int spotId) {
    for (const auto& s : spots_) {
        if (s->id() == spotId) return s.get();
    }
    return nullptr;
}

std::map<SpotType, int> Floor::freeCountByType() const {
    std::map<SpotType, int> counts{
        {SpotType::Small,  0},
        {SpotType::Medium, 0},
        {SpotType::Large,  0},
    };
    for (const auto& s : spots_) {
        if (s->isFree()) counts[s->type()]++;
    }
    return counts;
}
