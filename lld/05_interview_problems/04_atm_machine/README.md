# Problem 4 — ATM Machine

> Design an ATM (Automated Teller Machine).

This is a textbook *State-pattern + Strategy* problem. The interviewer wants to see: a clean state diagram, separation between "what to do" and "what state we're in," and pluggable cash-dispense logic.

---

## Step 1 — Clarify requirements

- "Operations supported?" → **Withdraw, deposit, balance inquiry, change PIN.** Transfers out of scope.
- "Card auth?" → **Insert card, enter PIN, 3 PIN attempts, then card blocked.**
- "Cash denominations?" → **₹100, ₹500, ₹2000.** Configurable. Out-of-cash handled.
- "Concurrency?" → **One user per ATM at a time. The bank backend can be hit concurrently from multiple ATMs (out of scope; mock).**
- "Timeouts / cancel?" → Mention as future hooks; v1 supports `cancel()` to eject card.

## Step 2 — Actors

- **Cardholder** — inserts card, enters PIN, performs operations.
- **Bank** (external) — verifies card+PIN, debits/credits accounts.
- **ATM technician** — refills cash. (Out of scope for v1.)

## Step 3 — Entities

- `ATM` — top-level facade, holds current state and cash inventory.
- `ATMState` (FSM) — `IdleState`, `HasCardState`, `AuthenticatedState`, `OutOfServiceState`.
- `Card` — number, holder, expiry.
- `BankService` — interface for `verifyPin`, `getBalance`, `debit`, `credit`.
- `CashDispenser` — owns denomination inventory; uses a `DispenseStrategy`.
- `DispenseStrategy` — `LargestFirstStrategy` (default).
- `Transaction` — record of each operation.

## Step 4 — Class diagram + state diagram

```mermaid
classDiagram
    class ATM {
        -state : ATMState
        -bank : BankService
        -dispenser : CashDispenser
        -currentCard : Card
        -pinAttempts : int
        +insertCard(c)
        +enterPin(pin)
        +selectWithdraw(amount)
        +selectBalance()
        +cancel()
    }
    class ATMState {
        <<interface>>
        +insertCard(atm, c)
        +enterPin(atm, pin)
        +selectWithdraw(atm, amt)
        +selectBalance(atm)
        +cancel(atm)
        +name()
    }
    class IdleState
    class HasCardState
    class AuthenticatedState
    class OutOfServiceState

    class BankService {
        <<interface>>
        +verifyPin(card, pin) bool
        +getBalance(card) double
        +debit(card, amt) bool
        +credit(card, amt)
    }
    class FakeBank
    class CashDispenser {
        -strategy
        -inventory
        +canDispense(amt) bool
        +dispense(amt) map
    }
    class DispenseStrategy {
        <<interface>>
        +pick(amt, inv) map
    }
    class LargestFirstStrategy

    ATM o--> ATMState
    ATMState <|.. IdleState
    ATMState <|.. HasCardState
    ATMState <|.. AuthenticatedState
    ATMState <|.. OutOfServiceState
    ATM --> BankService
    BankService <|.. FakeBank
    ATM --> CashDispenser
    CashDispenser --> DispenseStrategy
    DispenseStrategy <|.. LargestFirstStrategy
```

```mermaid
stateDiagram-v2
    [*] --> Idle
    Idle --> HasCard:           insertCard
    HasCard --> Authenticated:  enterPin (correct)
    HasCard --> Idle:           cancel / 3 wrong PINs (eject)
    Authenticated --> Authenticated: withdraw / balance / changePin
    Authenticated --> Idle:     cancel
    Idle --> OutOfService:      cashEmpty (admin)
    OutOfService --> Idle:      refill
```

## Step 5 — Patterns + principles

- **State** — `ATMState` with one class per mode. Each state knows which transitions are valid.
- **Strategy** — `DispenseStrategy` for choosing which denominations to dispense. Today: largest-first. Tomorrow: even-distribution, customer-preferred.
- **Singleton / DI** — `BankService` injected into the ATM (DIP).
- **Facade** — `ATM` is the public face; `BankService`, `CashDispenser`, and the FSM are hidden behind it.
- **Observer** — could publish `transaction` events to fraud detection (mentioned, not implemented).

Principles:
- **OCP** — adding a new operation (e.g. mini-statement) means adding methods to `ATMState` interface and one new method on each state. Better: add a fresh `MiniStatementCommand`.
- **DIP** — `ATM` knows only `BankService` interface; the real bank can be a remote service.
- **SRP** — `CashDispenser` is the only place that knows denominations; states don't.

## Step 6 — Code

Files:
- [`atm_state.h`](atm_state.h) / [`atm_state.cpp`](atm_state.cpp)
- [`card.h`](card.h)
- [`bank.h`](bank.h) / [`bank.cpp`](bank.cpp)
- [`dispenser.h`](dispenser.h) / [`dispenser.cpp`](dispenser.cpp)
- [`atm.h`](atm.h) / [`atm.cpp`](atm.cpp)
- [`main.cpp`](main.cpp)
- [`Makefile`](Makefile)

## Step 7 — Follow-ups

- **"How do you handle network failure to bank?"** → `BankService` returns `Result<T, Error>`; ATM moves to `Idle` and rolls back any partial cash dispense.
- **"How do you ensure atomicity (cash dispensed but bank debit fails)?"** → Two-phase: reserve at bank, dispense cash, commit at bank. If commit fails after dispense, reconcile via audit log.
- **"Receipt printing?"** → Decorator on `Transaction`'s post-hook (`PrintReceiptDecorator`).
- **"Multi-currency?"** → `CashDispenser` per currency; user picks at start.
- **"Card blocked after 3 PIN attempts?"** → Counter in `HasCardState`; on 3rd failure call `bank.blockCard(card)` and eject.
- **"What if the cash runs out mid-withdrawal?"** → `CashDispenser::canDispense` is checked *before* `bank.debit`. If even smaller amounts can't be assembled, refuse.
- **"How would you test this?"** → `BankService` is an interface; inject a `FakeBank`. State transitions are deterministic; assert state name after each call.
