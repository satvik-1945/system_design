#pragma once
#include "scheduling.h"
#include <memory>
#include <mutex>

class ElevatorDispatcher {
public:
    ElevatorDispatcher(std::vector<std::unique_ptr<Elevator>>& elevators,
                       std::unique_ptr<SchedulingStrategy> strategy)
        : elevators_(elevators), strategy_(std::move(strategy)) {}

    Elevator* dispatch(int floor, Direction dir);

    void setStrategy(std::unique_ptr<SchedulingStrategy> s);

private:
    std::vector<std::unique_ptr<Elevator>>& elevators_;
    std::unique_ptr<SchedulingStrategy>     strategy_;
    std::mutex                              mu_;
};
