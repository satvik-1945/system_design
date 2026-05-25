# Problem 9 — Inventory Management System

> Design an inventory management system for a warehouse / e-commerce store.

The interviewer is grading: do you separate Product (catalog item) from Stock (per-warehouse count)? Do you handle reservations correctly to avoid overselling?

---

## Step 1 — Clarify requirements

- Multi-warehouse? **Yes — one product can have stock in multiple warehouses.**
- Reservations? **Yes — held when an order is placed, decremented on ship, released on cancel.**
- Reorder triggers? **Yes — when available drops below threshold, raise a reorder event.**
- Concurrency? **Yes — many orders concurrently; protect counts.**

## Step 2 — Entities

- `Product` — SKU, name, price.
- `Warehouse` — id, location.
- `Stock` — `(productId, warehouseId)` -> available, reserved.
- `InventoryService` — facade: `reserve`, `release`, `ship`, `restock`, `availableTotal`.
- `ReorderObserver` — interface; default `EmailReorderObserver`.

## Step 3 — Class diagram

```mermaid
classDiagram
    class Product { id, name, price }
    class Warehouse { id, location }
    class Stock { productId, warehouseId, available, reserved }
    class InventoryService {
        -stocks
        -observers
        +reserve(productId, qty, warehouseId)
        +release(productId, qty, warehouseId)
        +ship(productId, qty, warehouseId)
        +restock(productId, qty, warehouseId)
    }
    class ReorderObserver {
        <<interface>>
        +onLowStock(s)
    }
    InventoryService o--> Stock
    InventoryService --> ReorderObserver
```

## Patterns
- **Observer** for low-stock alerts.
- **Repository** (DIP) for persistence.
- **Facade** — `InventoryService` is the entry point.

## Step 7 — Follow-ups
- Cross-warehouse fulfillment: split a single order across warehouses.
- Reservation timeout: auto-release after N minutes if not shipped.
- Optimistic locking on stock updates.
- Audit trail of every stock change.
