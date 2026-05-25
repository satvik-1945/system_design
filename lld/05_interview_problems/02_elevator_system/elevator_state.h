#pragma once
#include <memory>

class Elevator;

enum class Direction { Up, Down, Idle };

class ElevatorState {
public:
    virtual ~ElevatorState() = default;
    virtual void step(Elevator& e) = 0;     // one tick of time
    virtual const char* name() const = 0;
};

class IdleState        : public ElevatorState { public: void step(Elevator&) override; const char* name() const override { return "Idle"; } };
class MovingUpState    : public ElevatorState { public: void step(Elevator&) override; const char* name() const override { return "MovingUp"; } };
class MovingDownState  : public ElevatorState { public: void step(Elevator&) override; const char* name() const override { return "MovingDown"; } };
class StoppedState     : public ElevatorState { public: void step(Elevator&) override; const char* name() const override { return "Stopped"; } };
class MaintenanceState : public ElevatorState { public: void step(Elevator&) override; const char* name() const override { return "Maintenance"; } };
