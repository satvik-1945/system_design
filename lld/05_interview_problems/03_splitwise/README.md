# Problem 3 — Splitwise

> Design a Splitwise-like expense-splitting application.

This is the canonical *graph + ledger* LLD problem. The interviewer is grading: do you separate the expense model from split strategies? Do you compute net balances correctly? How would you simplify debts?

---

## Step 1 — Clarify requirements

- "Users, groups, expenses?" → **Yes. A user can be in multiple groups. Expenses can be 1:N or in a group.**
- "Split types?" → **Equal, Exact, Percentage.** Pluggable so we can add Shares later.
- "Currency?" → **Single currency for v1; multi-currency mentioned as a follow-up.**
- "Settlement / debt simplification?" → **Yes — show "X owes Y $Z." Debt simplification is bonus.**
- "Concurrency?" → **Multiple users posting expenses simultaneously; protect the ledger.**
- "Persistence?" → **In-memory; the interface should be repository-style so you can swap to DB.**

Functional:
- Add user, add group.
- Add expense (paid by one user, owed by N users) with a split strategy.
- View balance: per-user net, or for any pair `(A, B)`, who owes whom.
- Optional: simplify the debt graph.

## Step 2 — Actors

- **User** — pays / owes.
- **Group** — a set of users, just a logical container.
- **Application** — the facade.

## Step 3 — Entities

- `User`
- `Group`
- `Expense` — `paidBy`, `amount`, `splits[(user, owedAmount)]`, `description`.
- `SplitStrategy` (interface) — `EqualSplit`, `ExactSplit`, `PercentSplit`.
- `Ledger` — `balances[from][to] = amount`. Single source of truth for "who owes whom."
- `ExpenseRepository` — abstract; in-memory + DB-backed implementations.
- `Application` — facade: `addExpense`, `getBalance`, `simplifyDebts`.

## Step 4 — Class diagram

```mermaid
classDiagram
    class User { -id, name, email }
    class Group {
        -id, name
        -members : set~User~
        +addMember(u)
    }
    class Expense {
        -id, paidBy : User
        -totalAmount
        -splits : map~User, double~
        -description
    }
    class SplitStrategy {
        <<interface>>
        +computeSplits(total, payers, shares) map~User, double~
    }
    class EqualSplit
    class ExactSplit
    class PercentSplit

    class Ledger {
        -balances : map~User, map~User, double~~
        +applyExpense(e)
        +netBalance(user) double
        +pairwise(a, b) double
        +simplify() vector~Edge~
    }

    class Application {
        -users : map
        -groups : map
        -ledger
        +addExpense(...)
        +balanceFor(u)
    }

    SplitStrategy <|.. EqualSplit
    SplitStrategy <|.. ExactSplit
    SplitStrategy <|.. PercentSplit
    Group "many" --> "many" User
    Expense --> User : paidBy
    Application *-- Ledger
    Application ..> Expense
    Application ..> SplitStrategy
```

## Step 5 — Patterns + principles

- **Strategy** — `SplitStrategy` lets `EqualSplit / ExactSplit / PercentSplit` be swapped per expense.
- **Builder** — could build an `Expense` with optional notes / categories. We use a constructor here for brevity.
- **Repository** (DIP) — `ExpenseRepository` interface lets us swap in a SQL backend without touching `Application`.
- **Facade** — `Application` is the user-facing API; ledger and split strategies are implementation detail.
- **Observer** — could publish `BalanceChanged` events to email/notifications. Mentioned, not implemented.

Principles:
- **OCP** — adding `ShareSplit` is one new class.
- **SRP** — `Ledger` is the only place that mutates net balances; `SplitStrategy` is the only place that allocates per-user owed amounts.

## Step 6 — Code

Files:
- [`user.h`](user.h)
- [`split.h`](split.h) / [`split.cpp`](split.cpp)
- [`expense.h`](expense.h)
- [`ledger.h`](ledger.h) / [`ledger.cpp`](ledger.cpp)
- [`application.h`](application.h) / [`application.cpp`](application.cpp)
- [`main.cpp`](main.cpp)
- [`Makefile`](Makefile)

## Step 7 — Follow-ups

- **"Debt simplification."** → Sweep net balances; pair max-creditor with max-debtor; settle min(amount); repeat. Reduces N(N−1)/2 edges to ~N. Implemented as `Ledger::simplify()`.
- **"Multi-currency."** → Each expense carries a `Currency`; ledger stores per-currency balances; conversion happens at view time using a rates table.
- **"Group-only expenses."** → `Group::addExpense` enforces that all participants are members.
- **"Recurring expenses (rent)."** → `RecurringExpense` (Template Method) generates a regular `Expense` on schedule.
- **"Audit log."** → Persist every `addExpense` event with timestamp; needed for dispute resolution.
- **"Concurrent updates."** → `Ledger` uses `std::mutex`. For higher contention, partition by user pair.
