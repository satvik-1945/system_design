# State

> Allow an object to alter its behavior when its internal state changes. The object will appear to change its class.

**Interview frequency:** Very high. The model answer for Elevator, ATM, Vending Machine, Order workflow, TCP socket. Anywhere a system has a clear set of *modes* with valid transitions.

---

## Intent

Many objects have a *state* with rules about what's allowed in each state. A turnstile is locked or unlocked. An elevator is moving up, moving down, idle, or stopped. An ATM is awaiting card, awaiting PIN, awaiting amount, dispensing, idle.

Without State, you write a giant `switch` on a `state_` enum inside every method:

```cpp
void onCoinInserted() {
    switch (state_) {
        case LOCKED:    state_ = UNLOCKED;             break;
        case UNLOCKED:  /* refund? error? */            break;
        case BROKEN:    /* coin returned */             break;
    }
}
void onPush() {
    switch (state_) {
        case LOCKED:    /* alarm */                     break;
        case UNLOCKED:  state_ = LOCKED;                break;
        case BROKEN:    /* nothing */                   break;
    }
}
// every event has a switch. Adding a state edits every event.
```

State pattern replaces the switches with **polymorphism**. Each state is a class that knows what *its* responses are.

## Real-world analogy

A traffic light. In RED, the only valid transition is to GREEN. In GREEN, the only valid transition is to YELLOW. In YELLOW, only to RED. The light "behaves differently" in each state — same buttons, different responses.

## Class diagram

```mermaid
classDiagram
    class Turnstile {
        -state : State
        +setState(s)
        +insertCoin()
        +push()
    }
    class State {
        <<interface>>
        +insertCoin(t : Turnstile)
        +push(t : Turnstile)
    }
    class LockedState
    class UnlockedState

    Turnstile o--> State
    State <|.. LockedState
    State <|.. UnlockedState
```

## State diagram (the "happy path")

```mermaid
stateDiagram-v2
    [*] --> Locked
    Locked --> Unlocked: insertCoin
    Locked --> Locked: push (alarm)
    Unlocked --> Locked: push
    Unlocked --> Unlocked: insertCoin (refund)
```

## Solution

```cpp
class Turnstile;     // forward

class State {
public:
    virtual ~State() = default;
    virtual void insertCoin(Turnstile& t) = 0;
    virtual void push(Turnstile& t)       = 0;
    virtual const char* name() const      = 0;
};

class LockedState : public State {
public:
    void insertCoin(Turnstile& t) override;
    void push(Turnstile& t) override {
        std::cout << "[ALARM] gate is locked\n";
    }
    const char* name() const override { return "Locked"; }
};

class UnlockedState : public State {
public:
    void insertCoin(Turnstile& t) override {
        std::cout << "coin refunded (already unlocked)\n";
    }
    void push(Turnstile& t) override;
    const char* name() const override { return "Unlocked"; }
};

class Turnstile {
    std::unique_ptr<State> state_ = std::make_unique<LockedState>();
public:
    void setState(std::unique_ptr<State> s) { state_ = std::move(s); }
    void insertCoin() { state_->insertCoin(*this); }
    void push()       { state_->push(*this); }
    const char* stateName() const { return state_->name(); }
};

void LockedState::insertCoin(Turnstile& t) {
    std::cout << "click — unlocked\n";
    t.setState(std::make_unique<UnlockedState>());
}
void UnlockedState::push(Turnstile& t) {
    std::cout << "*pass through* — locking\n";
    t.setState(std::make_unique<LockedState>());
}
```

Adding a `BrokenState`? One new class. Existing states don't change.

## When to use State

- An object has a *clear set of modes* with allowed transitions
- Behavior of multiple operations changes together based on the mode
- You find yourself writing the same `switch (state_) { ... }` in 3+ methods
- You need to track / log / animate transitions

Common LLD systems that use State:

- ATM (`AwaitingCard`, `AwaitingPin`, `SelectingOption`, `DispensingCash`, `Idle`)
- Elevator (`Idle`, `MovingUp`, `MovingDown`, `Maintenance`)
- Order workflow (`Created`, `Paid`, `Shipped`, `Delivered`, `Cancelled`)
- Vending machine (`Idle`, `HasMoney`, `Dispensing`, `OutOfStock`)

## When NOT to use State

- The object has 2 modes and 2 events. Just use a boolean and a couple of `if`s.
- Transitions are dynamic / data-driven (a workflow engine that loads transitions from config). Then a *table-driven* state machine is better than polymorphic states.
- You don't need different *behavior* per state, just different *data*. That's just a field, not State pattern.

## Pros and cons

Pros:

- Each state's logic lives in one place
- Adding a new state is one new class (OCP)
- Transitions are explicit and reviewable
- Behavior in each state is testable in isolation

Cons:

- More classes
- A simple "just one boolean" can become 3 classes for a 2-state machine — overkill
- You have to decide: do states own transitions (more decentralized), or does the context? Both are valid; pick one.

## Two flavors of "who owns the transition?"

### A. State-owned transitions (the GoF version, used above)

```cpp
void LockedState::insertCoin(Turnstile& t) {
    t.setState(std::make_unique<UnlockedState>());
}
```

The current state decides the next state. **More decentralized.** Each state knows about the states it can transition to. Ideal when transitions are concentrated per state.

### B. Context-owned transitions (table-driven)

```cpp
// in the context:
state_ = transitionTable_.at({state_, event});
```

The context holds a table `(currentState, event) -> nextState`. **More centralized.** Ideal when transitions are configurable, when you want to render the FSM as a diagram automatically, or when the rules come from data.

For interviews, **prefer the state-owned version** unless the prompt screams "configurable workflow."

## Pattern collisions

- **vs Strategy** — In Strategy, the *client* picks the algorithm. In State, the *object itself* changes its mode based on transitions. From the outside they look identical (a context delegates to a swappable inner object); the difference is *who decides which one*.
- **vs Command** — Command turns a request into an object; State turns a *mode* into an object. Command + State frequently coexist.
- **vs `if`-cascade on enum** — The `enum`-based FSM is the bad version that State pattern fixes.

## Common interview follow-ups

- **"How do you log transitions?"** → Add a hook in `Turnstile::setState` that logs `oldState -> newState`.
- **"How do you make transitions thread-safe?"** → Mutex around `setState` and the operation that triggers it. Or use atomic state references.
- **"How do you handle an invalid event?"** → Each state's method either ignores, throws, or transitions to an `ErrorState`. Document the policy.
- **"How would you serialize the state for persistence?"** → Tag each state with a name; persist the name; reconstruct from name on load.
- **"Why not just use `enum`?"** → It works for small FSMs, but adding a state means editing every `switch`, which is exactly what State pattern fixes.

## Code

See [`state.cpp`](state.cpp) for a turnstile and a vending machine, both using State.

## Practice

See [`practice.md`](practice.md).

---

Continue to [Command →](../04_command/README.md)
