#include "building.h"
#include <iostream>

Building::Building(int numFloors, int numElevators,
                   std::unique_ptr<SchedulingStrategy> strategy)
    : numFloors_(numFloors)
{
    for (int i = 0; i < numElevators; ++i) {
        elevators_.push_back(std::make_unique<Elevator>(i));
    }
    dispatcher_ = std::make_unique<ElevatorDispatcher>(elevators_, std::move(strategy));
}

void Building::callElevator(int floor, Direction dir) {
    if (floor < 0 || floor >= numFloors_) return;
    dispatcher_->dispatch(floor, dir);
}

void Building::selectFloor(int elevatorId, int floor) {
    if (elevatorId < 0 || elevatorId >= static_cast<int>(elevators_.size())) return;
    if (floor < 0 || floor >= numFloors_) return;
    elevators_[static_cast<size_t>(elevatorId)]->requestFloor(floor);
    std::cout << "  in-cabin: E" << elevatorId << " -> floor " << floor << '\n';
}

void Building::tick() {
    for (auto& e : elevators_) e->step();
}
