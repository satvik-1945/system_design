# Strategy

> Define a family of algorithms, encapsulate each one, and make them interchangeable.

**Interview frequency:** Extremely high. Used in pricing (Parking Lot, Vending Machine), pathfinding (Snake), payment routing (ATM), sorting, compression, encryption.

---

## Intent

You have a context object whose behavior includes one *step* that varies. Strategy lets you encapsulate each variation as a separate class and swap them at runtime.

It is OCP made concrete. New variations are new classes; old code doesn't change.

## Real-world analogy

A taxi-routing app. The fastest route, the cheapest route, the scenic route — same input (origin, destination), different algorithm. The app has a `RouteStrategy` slot you can swap.

## Problem (without Strategy)

```cpp
class PricingService {
public:
    double price(const std::string& mode, double base, int hours) {
        if (mode == "flat")        return base;
        if (mode == "hourly")      return base * hours;
        if (mode == "weekend")     return base * hours * 1.5;
        // every new pricing model means editing this class
        return 0;
    }
};
```

Every new pricing model edits `PricingService`. Violates **OCP**. Tests must cover every branch every time. Bugs in one branch corrupt the others.

## Solution

```cpp
class PricingStrategy {
public:
    virtual ~PricingStrategy() = default;
    virtual double price(double base, int hours) const = 0;
};

class FlatPricing : public PricingStrategy {
public:
    double price(double base, int) const override { return base; }
};

class HourlyPricing : public PricingStrategy {
public:
    double price(double base, int hrs) const override { return base * hrs; }
};

class WeekendPricing : public PricingStrategy {
public:
    double price(double base, int hrs) const override { return base * hrs * 1.5; }
};

class PricingService {
    std::unique_ptr<PricingStrategy> strategy_;
public:
    explicit PricingService(std::unique_ptr<PricingStrategy> s) : strategy_(std::move(s)) {}
    void setStrategy(std::unique_ptr<PricingStrategy> s) { strategy_ = std::move(s); }
    double price(double base, int hours) const { return strategy_->price(base, hours); }
};
```

A new pricing model is one new class. `PricingService` doesn't change.

## Class diagram

```mermaid
classDiagram
    class PricingService {
        -strategy : PricingStrategy
        +setStrategy(s)
        +price(base, hours) double
    }
    class PricingStrategy {
        <<interface>>
        +price(base, hours) double
    }
    class FlatPricing
    class HourlyPricing
    class WeekendPricing

    PricingService --> PricingStrategy
    PricingStrategy <|.. FlatPricing
    PricingStrategy <|.. HourlyPricing
    PricingStrategy <|.. WeekendPricing
```

## When to use Strategy

- One step of an algorithm has multiple interchangeable implementations
- You expect more variations to arrive
- You want runtime configurability (swap at any time)
- You have an `if/else` cascade or a giant `switch` on a "type" field — it's begging for Strategy
- You want to unit-test each variation in isolation

## When NOT to use Strategy

- There are exactly two variations and you don't expect more — a boolean flag is fine
- The variation is so trivial (`return x * 2;`) that a class for it is overkill
- The variations need *very different* method signatures — that's a sign they're not really siblings

## Pros and cons

Pros:

- OCP: add new variations without touching the context
- Each variation is testable in isolation
- Strategies can be swapped at runtime (config, A/B test, user preference)
- Removes giant `if/else` cascades

Cons:

- More classes
- The client must know the strategies exist and pick one
- Strategies don't share state easily (because they're separate)

## Strategy + std::function — the lightweight C++ idiom

If the strategy is a single function with a simple signature, you don't need a class hierarchy at all:

```cpp
class PricingService {
    std::function<double(double, int)> price_;
public:
    explicit PricingService(std::function<double(double, int)> f) : price_(std::move(f)) {}
    double price(double base, int hours) const { return price_(base, hours); }
};

PricingService flat([](double b, int)    { return b; });
PricingService hourly([](double b, int h){ return b * h; });
```

Trade-off: more concise, but you lose the named-class discoverability and you can't have polymorphic state per strategy. For interviews, **prefer the class hierarchy**: it's the textbook answer.

## Pattern collisions

- **vs State** — In Strategy, the *client* picks the algorithm. In State, the *object* changes its own state internally based on transitions. Strategy = "I tell you how to do it." State = "I am in mode X right now."
- **vs Template Method** — Template Method uses *inheritance* and a fixed skeleton with overridable steps. Strategy uses *composition* and a swappable algorithm. Composition > inheritance, so Strategy wins more often in modern code.
- **vs Command** — Command encapsulates *one request*. Strategy encapsulates *one algorithm*.

## Common interview follow-ups

- **"How would you select the strategy at runtime from a config string?"** → Combine with a Factory.
- **"How would you add caching to one of the strategies?"** → Decorator the strategy. Beautiful composition.
- **"How would you support combining two strategies?"** → Composite Strategy: a strategy that delegates to a list of others and aggregates.
- **"What about thread safety?"** → Strategy objects are usually stateless; if not, lock the mutable bit.
- **"Strategy vs functional approach?"** → For a single function, `std::function` is fine. For multiple methods or per-strategy state, use the class.

## Code

See [`strategy.cpp`](strategy.cpp) for parking-lot pricing strategies, plus a **Strategy + Factory** example showing how strategies are typically selected from config.

## Practice

See [`practice.md`](practice.md).

---

Continue to [Observer →](../02_observer/README.md)
