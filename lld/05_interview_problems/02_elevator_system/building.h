#pragma once
#include "dispatcher.h"

class Building {
public:
    Building(int numFloors, int numElevators,
             std::unique_ptr<SchedulingStrategy> strategy);

    int numFloors() const { return numFloors_; }
    int numElevators() const { return static_cast<int>(elevators_.size()); }

    void callElevator(int floor, Direction dir);
    void selectFloor(int elevatorId, int floor);   // in-cabin button
    void tick();                                   // advance simulation by 1 step

private:
    int                                       numFloors_;
    std::vector<std::unique_ptr<Elevator>>    elevators_;
    std::unique_ptr<ElevatorDispatcher>       dispatcher_;
};
