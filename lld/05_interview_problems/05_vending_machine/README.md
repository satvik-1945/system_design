# Problem 5 — Vending Machine

> Design a vending machine.

A simpler cousin of the ATM: a State machine plus an Inventory. The interviewer is checking whether you can model "money in, item out" with clear states.

---

## Step 1 — Clarify requirements

- "Items?" → **Multiple SKUs, each with a price and stock count.**
- "Coins / notes accepted?" → **Coins ₹1, ₹2, ₹5, ₹10, ₹20 + notes ₹50, ₹100. Configurable.**
- "Change?" → **Yes — return change in fewest coins/notes (greedy).**
- "Cancel?" → **Yes — refund everything inserted.**
- "Out of stock / out of change?** → Reject and refund.**
- "Concurrency?" → **One user at a time. Mention thread-safety as a follow-up.**

## Step 2 — Actors

- **Customer** — inserts money, selects item, takes item + change.
- **Restocker** — refills items + change inventory.

## Step 3 — Entities

- `VendingMachine` — facade.
- `Item` — code (e.g., "A1"), name, price.
- `Inventory` — `code -> count`.
- `CashRegister` — denominations + counts; computes change.
- `VMState` (FSM) — `IdleState`, `HasMoneyState`, `DispensingState`, `OutOfStockState`.
- `RefundStrategy` — interface; `GreedyRefund` (default).

## Step 4 — Class + state diagrams

```mermaid
classDiagram
    class VendingMachine {
        -state : VMState
        -inventory : Inventory
        -register : CashRegister
        -credit : int
        +insertCoin(value)
        +selectItem(code)
        +cancel()
    }
    class VMState {
        <<interface>>
        +insertCoin(vm, v)
        +selectItem(vm, code)
        +cancel(vm)
        +name()
    }
    class IdleState
    class HasMoneyState
    class DispensingState
    class OutOfStockState

    class CashRegister {
        +deposit(value)
        +makeChange(amount) map
    }

    VendingMachine o--> VMState
    VMState <|.. IdleState
    VMState <|.. HasMoneyState
    VMState <|.. DispensingState
    VMState <|.. OutOfStockState
```

```mermaid
stateDiagram-v2
    [*] --> Idle
    Idle --> HasMoney:    insertCoin
    HasMoney --> HasMoney: insertCoin
    HasMoney --> Dispensing: selectItem (priced + in stock + can refund)
    HasMoney --> Idle:    cancel (refund)
    Dispensing --> Idle:  done
    Idle --> OutOfStock:  allEmpty (admin)
```

## Step 5 — Patterns + principles

- **State** — `VMState` per mode.
- **Strategy** — `RefundStrategy` (greedy). Tomorrow: ChangeMinimizingStrategy.
- **Facade** — `VendingMachine` exposes the public API; states + register are hidden.
- **Singleton** — could fit but unnecessary for the prompt.

## Step 6 — Code

Files: `item.h`, `inventory.h/cpp`, `cash_register.h/cpp`, `vm_state.h/cpp`, `vending_machine.h/cpp`, `main.cpp`, `Makefile`.

## Step 7 — Follow-ups

- **"What if change can't be made (denomination shortfall)?"** → Reject before dispensing; refund inserted credit.
- **"Restocking interface?"** → `Inventory::restock(code, count)`, `CashRegister::depositRoll(denom, count)`.
- **"Multiple customers concurrently?"** → Mutex around state transitions; or one machine per customer queue.
- **"Audit / sales report?"** → Log every dispensed item to a `SalesLog` (Observer or Repository).
- **"Loyalty discounts?"** → Strategy on price calculation given a loyalty card.
