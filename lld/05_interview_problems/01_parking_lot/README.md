# Problem 1 — Parking Lot

> Design a parking lot system.

This is the single most-asked LLD interview problem in history. Every Big-Tech LLD round tries some variant. Master it and you have a template for half the other problems in this folder.

---

## Step 1 — Clarify requirements

Ask these out loud:

- "Multiple floors? Multiple lots?" → **Multi-floor, single lot for the prompt; design so multi-lot is easy to bolt on.**
- "Vehicle types?" → **Bike, Car, Truck.** Bike fits Small/Medium/Large; Car fits Medium/Large; Truck fits Large only.
- "Pricing?" → **Hourly rate per vehicle type.** Day-of-week strategies could plug in later.
- "Reservations?" → **Out of scope for v1.** Walk-ins only.
- "Concurrency?" → **Yes — model concurrent entry/exit at a high level (mutex around shared state).**
- "Persistence?" → **In-memory; mention DB-backed as a follow-up.**

Functional requirements:
- Vehicle enters → system finds a fitting free spot → issues `Ticket`.
- Vehicle exits with `Ticket` → system computes price → returns `Receipt`, frees spot.
- Display board shows free spot count per type per floor.

Non-functional:
- Thread-safe park / unpark.
- Pricing is swappable at runtime (Strategy).
- Easy to add new vehicle types (OCP).

## Step 2 — Actors

- **Customer** — drives in, parks, drives out.
- **Attendant / System** — issues tickets, accepts payment.
- **Admin** — adds/removes spots, changes pricing.
- **PaymentProcessor** (external) — actually charges.

## Step 3 — Entities

- `ParkingLot` — top-level facade.
- `Floor` — owns spots.
- `ParkingSpot` (abstract) — `BikeSpot`, `CarSpot`, `TruckSpot`.
- `Vehicle` (abstract) — `Bike`, `Car`, `Truck`.
- `Ticket` — issued at entry; immutable.
- `Receipt` — issued at exit.
- `PricingStrategy` — interface; `HourlyPricing`, `WeekendPricing`, …
- `DisplayBoard` — observer of free-spot counts.

## Step 4 — Class diagram

```mermaid
classDiagram
    class ParkingLot {
        -floors : vector~Floor~
        -strategy : PricingStrategy
        -tickets : map
        +parkVehicle(v) Ticket
        +unparkVehicle(t) Receipt
    }
    class Floor {
        -id : int
        -spots : vector~ParkingSpot~
        +findFreeSpot(type) ParkingSpot
        +freeCountByType() map
    }
    class ParkingSpot {
        <<abstract>>
        -id : int
        -type : SpotType
        -occupiedBy : Vehicle
        +canFit(v) bool
        +park(v)
        +leave()
    }
    class BikeSpot
    class CarSpot
    class TruckSpot

    class Vehicle {
        <<abstract>>
        -plate : string
        +type() VehicleType
    }
    class Bike
    class Car
    class Truck

    class PricingStrategy {
        <<interface>>
        +price(type, hours) double
    }

    class Ticket {
        -id, plate, spotId, floorId, parkedAt
    }
    class Receipt {
        -ticket, exitedAt, hours, amount
    }

    ParkingLot "1" *-- "many" Floor
    Floor      "1" *-- "many" ParkingSpot
    ParkingSpot <|-- BikeSpot
    ParkingSpot <|-- CarSpot
    ParkingSpot <|-- TruckSpot
    Vehicle <|-- Bike
    Vehicle <|-- Car
    Vehicle <|-- Truck
    ParkingLot --> PricingStrategy
```

## Step 5 — Patterns + principles

- **Singleton** — `ParkingLot::getInstance()` for the single-lot prompt. (Drop in favor of a registry if multi-lot.)
- **Strategy** — `PricingStrategy` so pricing schemes are swappable.
- **Factory** — `Vehicle` and `ParkingSpot` constructors hidden behind small factories that read a type enum.
- **Observer** — `DisplayBoard` subscribes to the lot's "spot freed/occupied" events.
- **State** — `ParkingSpot` could use State for `Free / Occupied / Reserved`. We use a simple `occupiedBy_` pointer for brevity (note this in the interview).

Principles applied:
- **OCP** — adding `ElectricVehicle` and `EVSpot` is one new file each.
- **DIP** — `ParkingLot` holds `PricingStrategy*`, never a concrete class.
- **SRP** — `Floor` owns spot lookup; `ParkingLot` orchestrates; `PricingStrategy` prices; `Receipt` formats.

## Step 6 — Code

Multi-file project. Build with `make`:

```bash
make            # produces ./app
./app
make clean
```

Files:
- [`vehicle.h`](vehicle.h) / [`vehicle.cpp`](vehicle.cpp)
- [`parking_spot.h`](parking_spot.h) / [`parking_spot.cpp`](parking_spot.cpp)
- [`floor.h`](floor.h) / [`floor.cpp`](floor.cpp)
- [`pricing.h`](pricing.h) / [`pricing.cpp`](pricing.cpp)
- [`ticket.h`](ticket.h)
- [`parking_lot.h`](parking_lot.h) / [`parking_lot.cpp`](parking_lot.cpp)
- [`main.cpp`](main.cpp) — driver
- [`Makefile`](Makefile)

## Step 7 — Follow-ups (and the answers)

- **"Make it thread-safe."** → `std::mutex` in `ParkingLot`. We already do this. For higher throughput, per-floor mutexes.
- **"Multiple lots."** → Replace Singleton with `ParkingLotManager` keyed by lot ID. Each `ParkingLot` is independent.
- **"Add EV charging."** → New `ElectricVehicle` + `EVSpot` (extends `ParkingSpot`); pricing gets an EV strategy. Existing classes untouched (OCP).
- **"Add reservations."** → New `ParkingSpot` state `Reserved`; `parkVehicle` accepts an optional `reservationId`; reservations expire if not used in N minutes.
- **"What if the lot is full?"** → `parkVehicle` returns `std::optional<Ticket>` (or throws `LotFullException`).
- **"Persistent state?"** → Add a `ParkingRepository` interface; `InMemoryRepo` for tests, `SqlRepo` for prod (DIP).
- **"Pricing rules from config?"** → `StrategyFactory` that reads a config file at startup.
- **"How would you scale to 100 lots?"** → Each lot is independent; partition by lot ID. The bottleneck moves to the `Manager` (use sharding).
