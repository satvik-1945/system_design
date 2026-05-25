# Problem 10 — Car Rental System

> Design a car rental system (Hertz, Zoomcar, Enterprise).

A *catalog + reservation* problem. The interviewer is checking: do you separate the car from the reservation? Do you correctly handle date-range overlap to prevent double booking?

---

## Step 1 — Clarify requirements

- "Multiple stores?" → Yes. A car belongs to a store; can be returned to a different store (one-way) — out of scope for v1.
- "Vehicle classes?" → Economy, Sedan, SUV; pricing differs.
- "Reservation has a date range." → Yes; a car is unavailable for any overlapping range.
- "Cancellation policy?" → Out of scope for v1; refund 100% if cancelled before pickup.

## Step 2 — Entities

- `Customer` — id, name, license.
- `Store` — id, location.
- `Car` — id, vin, model, type, storeId.
- `Reservation` — id, customerId, carId, fromDate, toDate, status.
- `RentalService` — facade.
- `PricingStrategy` — per-class daily rate, swappable.

## Step 3 — Class diagram

```mermaid
classDiagram
    class Customer { id, name, license }
    class Car { id, model, type, storeId }
    class Reservation { id, customerId, carId, from, to, status }
    class RentalService {
        -cars
        -reservations
        +search(type, from, to) Car[]
        +book(custId, carId, from, to) Reservation
        +cancel(resId)
        +pickup(resId)
        +returnCar(resId)
    }
    RentalService o--> Car
    RentalService o--> Reservation
```

## Patterns
- **Strategy** for pricing.
- **Repository** for cars and reservations.
- **Facade** — `RentalService`.

## Step 7 — Follow-ups
- One-way rentals (drop-off at a different store).
- Insurance add-on (Decorator over rental cost).
- Loyalty discounts (Strategy).
- Concurrency: prevent two customers booking the same car for overlapping ranges (DB transaction or in-memory mutex).
