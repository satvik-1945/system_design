#include "elevator.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <iostream>

Elevator::Elevator(int id, int currentFloor)
    : id_(id), currentFloor_(currentFloor),
      state_(std::make_unique<IdleState>()) {}

int Elevator::currentFloor() const {
    std::lock_guard<std::mutex> lk(mu_);
    return currentFloor_;
}

Direction Elevator::direction() const {
    std::lock_guard<std::mutex> lk(mu_);
    return direction_;
}

const char* Elevator::stateName() const {
    std::lock_guard<std::mutex> lk(mu_);
    return state_->name();
}

bool Elevator::isInService() const {
    std::lock_guard<std::mutex> lk(mu_);
    return std::strcmp(state_->name(), "Maintenance") != 0;
}

void Elevator::requestFloor(int floor) {
    std::lock_guard<std::mutex> lk(mu_);
    requests_.insert(floor);
}

void Elevator::step() {
    std::lock_guard<std::mutex> lk(mu_);
    state_->step(*this);
    std::cout << "  E" << id_ << " floor=" << currentFloor_
              << " dir="    << (direction_ == Direction::Up ? "UP"
                              : direction_ == Direction::Down ? "DN" : "--")
              << " state="  << state_->name()
              << " pending=" << requests_.size() << '\n';
}

void Elevator::setState(std::unique_ptr<ElevatorState> s) {
    state_ = std::move(s);
}

int Elevator::costForRequest(int floor, Direction dir) const {
    std::lock_guard<std::mutex> lk(mu_);
    int distance = std::abs(currentFloor_ - floor);
    int cost = distance;
    if (direction_ == Direction::Up   && floor < currentFloor_) cost += 10;
    if (direction_ == Direction::Down && floor > currentFloor_) cost += 10;
    if (direction_ != Direction::Idle && direction_ != dir)     cost += 5;
    return cost;
}

int Elevator::currentFloorUnlocked() const { return currentFloor_; }
Direction Elevator::directionUnlocked() const { return direction_; }

// ====================================================================
// State implementations — called by Elevator::step() with mu_ HELD.
// They MUST NOT call any locking accessors on Elevator. Use the
// *Unlocked accessors and direct member functions instead.
// ====================================================================

void IdleState::step(Elevator& e) {
    auto& reqs = e.requests();
    if (reqs.empty()) {
        e.setDirection(Direction::Idle);
        return;
    }
    int target = *reqs.begin();
    int cur    = e.currentFloorUnlocked();
    if (target > cur) {
        e.setDirection(Direction::Up);
        e.setState(std::make_unique<MovingUpState>());
    } else if (target < cur) {
        e.setDirection(Direction::Down);
        e.setState(std::make_unique<MovingDownState>());
    } else {
        e.setState(std::make_unique<StoppedState>());
    }
}

void MovingUpState::step(Elevator& e) {
    e.setCurrentFloor(e.currentFloorUnlocked() + 1);
    int cur = e.currentFloorUnlocked();
    if (e.requests().count(cur)) {
        e.requests().erase(cur);
        e.setState(std::make_unique<StoppedState>());
    }
}

void MovingDownState::step(Elevator& e) {
    e.setCurrentFloor(e.currentFloorUnlocked() - 1);
    int cur = e.currentFloorUnlocked();
    if (e.requests().count(cur)) {
        e.requests().erase(cur);
        e.setState(std::make_unique<StoppedState>());
    }
}

void StoppedState::step(Elevator& e) {
    auto& reqs = e.requests();
    if (reqs.empty()) {
        e.setDirection(Direction::Idle);
        e.setState(std::make_unique<IdleState>());
        return;
    }
    int  cur      = e.currentFloorUnlocked();
    auto curDir   = e.directionUnlocked();
    bool hasAbove = std::any_of(reqs.begin(), reqs.end(), [&](int f){ return f > cur; });
    bool hasBelow = std::any_of(reqs.begin(), reqs.end(), [&](int f){ return f < cur; });

    if (curDir == Direction::Up && hasAbove) {
        e.setState(std::make_unique<MovingUpState>());
    } else if (curDir == Direction::Down && hasBelow) {
        e.setState(std::make_unique<MovingDownState>());
    } else if (hasAbove) {
        e.setDirection(Direction::Up);
        e.setState(std::make_unique<MovingUpState>());
    } else if (hasBelow) {
        e.setDirection(Direction::Down);
        e.setState(std::make_unique<MovingDownState>());
    } else {
        e.setDirection(Direction::Idle);
        e.setState(std::make_unique<IdleState>());
    }
}

void MaintenanceState::step(Elevator&) { /* parked */ }
