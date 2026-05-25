#pragma once
#include "elevator.h"
#include <memory>
#include <vector>

class SchedulingStrategy {
public:
    virtual ~SchedulingStrategy() = default;
    virtual Elevator* pick(const std::vector<std::unique_ptr<Elevator>>& elevators,
                           int floor, Direction dir) = 0;
    virtual const char* name() const = 0;
};

class NearestStrategy : public SchedulingStrategy {
public:
    Elevator* pick(const std::vector<std::unique_ptr<Elevator>>& elevators,
                   int floor, Direction dir) override;
    const char* name() const override { return "nearest"; }
};

class RoundRobinStrategy : public SchedulingStrategy {
public:
    Elevator* pick(const std::vector<std::unique_ptr<Elevator>>& elevators,
                   int floor, Direction dir) override;
    const char* name() const override { return "round-robin"; }
private:
    size_t next_ = 0;
};
