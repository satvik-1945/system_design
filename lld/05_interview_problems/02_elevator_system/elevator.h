#pragma once
#include "elevator_state.h"
#include <memory>
#include <mutex>
#include <set>

class Elevator {
public:
    Elevator(int id, int currentFloor = 0);

    int       id()           const { return id_; }
    int       currentFloor() const;
    Direction direction()    const;
    const char* stateName()  const;
    bool      isInService()  const;

    void requestFloor(int floor);
    void step();   // one tick

    // Accessors used by states. Caller must already hold mu_.
    void               setState(std::unique_ptr<ElevatorState> s);
    void               setCurrentFloor(int f) { currentFloor_ = f; }
    void               setDirection(Direction d) { direction_ = d; }
    std::set<int>&     requests()       { return requests_; }
    const std::set<int>& requests() const { return requests_; }
    int                currentFloorUnlocked() const;
    Direction          directionUnlocked()    const;

    // Cost heuristic used by the dispatcher (lower = better fit).
    int costForRequest(int floor, Direction dir) const;

private:
    const int                       id_;
    int                             currentFloor_;
    Direction                       direction_  = Direction::Idle;
    std::unique_ptr<ElevatorState>  state_;
    std::set<int>                   requests_;
    mutable std::mutex              mu_;
};
