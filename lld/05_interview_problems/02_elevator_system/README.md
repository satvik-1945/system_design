# Problem 2 — Elevator System

> Design an elevator system for a multi-story building.

This is the canonical *state-machine + scheduling* LLD problem. The interviewer is grading: "Did the candidate model the FSM cleanly? Did they think about scheduling strategy? Did they handle multiple elevators?"

---

## Step 1 — Clarify requirements

- "How many elevators?" → **N elevators, configurable.**
- "How many floors?" → **F floors.**
- "Who triggers requests?" → **External calls (floor button, with up/down direction); internal calls (in-cabin floor button).**
- "Scheduling — first-come-first-served, or smart?" → **Pluggable Strategy. Default: nearest-elevator-going-the-right-way.**
- "Capacity / weight limits?" → **Out of scope for v1; mention as a follow-up.**
- "Open/close door explicitly?" → **Modeled as states.**
- "Concurrency?" → **Many requests arrive concurrently; the dispatcher must be thread-safe.**

## Step 2 — Actors

- **Passenger** — presses external button on a floor, then internal floor button inside the cabin.
- **Maintenance** — takes an elevator out of service.
- **Dispatcher** — internal scheduler.

## Step 3 — Entities

- `Building` — owns floors and the dispatcher.
- `Elevator` — one cabin; has state, current floor, requested-floor queue.
- `ElevatorState` (FSM) — `Idle`, `MovingUp`, `MovingDown`, `Stopped` (doors open), `Maintenance`.
- `Direction` — `Up`, `Down`, `Idle`.
- `Request` — origin floor + direction (external) or destination floor (internal).
- `ElevatorDispatcher` — picks which elevator handles a request.
- `SchedulingStrategy` — interface; concrete `NearestStrategy`, `RoundRobinStrategy`.

## Step 4 — Class diagram + state diagram

```mermaid
classDiagram
    class Building {
        -floors : int
        -elevators : vector~Elevator~
        -dispatcher : ElevatorDispatcher
        +callElevator(floor, dir)
    }
    class Elevator {
        -id, currentFloor, direction
        -state : ElevatorState
        -requests : set~int~
        +addRequest(floor)
        +step()
    }
    class ElevatorState {
        <<interface>>
        +step(e : Elevator)
        +name()
    }
    class IdleState
    class MovingUpState
    class MovingDownState
    class StoppedState
    class MaintenanceState

    class ElevatorDispatcher {
        -strategy
        +dispatch(req)
    }
    class SchedulingStrategy {
        <<interface>>
        +pick(elevators, req) Elevator
    }
    class NearestStrategy
    class RoundRobinStrategy

    Building *-- Elevator
    Building *-- ElevatorDispatcher
    ElevatorDispatcher --> SchedulingStrategy
    Elevator o--> ElevatorState
    ElevatorState <|.. IdleState
    ElevatorState <|.. MovingUpState
    ElevatorState <|.. MovingDownState
    ElevatorState <|.. StoppedState
    ElevatorState <|.. MaintenanceState
    SchedulingStrategy <|.. NearestStrategy
    SchedulingStrategy <|.. RoundRobinStrategy
```

```mermaid
stateDiagram-v2
    [*] --> Idle
    Idle --> MovingUp:    requestAbove
    Idle --> MovingDown:  requestBelow
    MovingUp --> Stopped: arriveAtRequest
    MovingDown --> Stopped: arriveAtRequest
    Stopped --> MovingUp:  pendingAbove
    Stopped --> MovingDown:pendingBelow
    Stopped --> Idle:      noPending
    Idle --> Maintenance:  takeOutOfService
    Maintenance --> Idle:  putBackInService
```

## Step 5 — Patterns + principles

- **State** — `IdleState`, `MovingUpState`, `MovingDownState`, `StoppedState`, `MaintenanceState`. Each owns its transitions. Interview gold.
- **Strategy** — `SchedulingStrategy` swappable: nearest, round-robin, energy-optimized.
- **Singleton** (or DI) — `ElevatorDispatcher` instance per building.
- **Command** — every passenger press could be a `Request` command; useful for replay/audit (mentioned, not implemented in v1).
- **Observer** — display panels on each floor subscribe to elevator events (out of scope for v1).
- **OCP** — adding a new state (`OverloadState`) or new scheduling strategy is one new class.

## Step 6 — Code

Multi-file project. Build with `make`.

Files:
- [`elevator_state.h`](elevator_state.h) / [`elevator_state.cpp`](elevator_state.cpp)
- [`elevator.h`](elevator.h) / [`elevator.cpp`](elevator.cpp)
- [`scheduling.h`](scheduling.h) / [`scheduling.cpp`](scheduling.cpp)
- [`dispatcher.h`](dispatcher.h) / [`dispatcher.cpp`](dispatcher.cpp)
- [`building.h`](building.h) / [`building.cpp`](building.cpp)
- [`main.cpp`](main.cpp)
- [`Makefile`](Makefile)

The `step()` method on each elevator simulates one tick of time. The driver runs N ticks to demonstrate behavior.

## Step 7 — Follow-ups

- **"Now make it thread-safe."** → Each `Elevator` already wraps state changes in its own mutex; the `Dispatcher` locks while picking.
- **"Capacity / weight limit."** → New state `OverloadState`; `boardPassenger()` rejects if over capacity.
- **"VIP elevator."** → Tag elevators with capabilities (`isVip`); dispatch strategy filters by capability.
- **"Energy-aware scheduling."** → New `EnergyOptimalStrategy` that consolidates requests onto fewer cabins.
- **"How do you simulate?"** → Tick-based loop where each elevator's `step()` advances one floor / changes one state. Useful for testing.
- **"Multiple buildings."** → Each building owns its own `Dispatcher`; they don't talk to each other.
- **"Persistence after a power cut."** → Each elevator persists its state and pending requests; on boot, restore.
