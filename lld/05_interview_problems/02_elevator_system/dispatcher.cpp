#include "dispatcher.h"
#include <iostream>

Elevator* ElevatorDispatcher::dispatch(int floor, Direction dir) {
    std::lock_guard<std::mutex> lk(mu_);
    Elevator* e = strategy_->pick(elevators_, floor, dir);
    if (!e) {
        std::cout << "  no elevator available for floor " << floor << '\n';
        return nullptr;
    }
    e->requestFloor(floor);
    std::cout << "  dispatch (" << strategy_->name() << ")"
              << " floor=" << floor
              << " dir=" << (dir == Direction::Up ? "UP" : dir == Direction::Down ? "DN" : "--")
              << " -> E" << e->id() << '\n';
    return e;
}

void ElevatorDispatcher::setStrategy(std::unique_ptr<SchedulingStrategy> s) {
    std::lock_guard<std::mutex> lk(mu_);
    strategy_ = std::move(s);
}
