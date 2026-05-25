# Observer

> Define a one-to-many dependency between objects so that when one object changes state, all of its dependents are notified and updated automatically.

**Interview frequency:** High. Used in event systems, GUI, pub/sub, stock tickers, parking-lot display boards, real-time dashboards.

---

## Intent

When *one* object's state change should ripple to *many* objects, you have two choices:

1. The source explicitly calls each dependent — fragile, requires the source to know about every dependent.
2. The source publishes an event; dependents subscribe at startup. **Observer.**

## Real-world analogy

A YouTube channel and its subscribers. The channel doesn't call each subscriber on the phone. It publishes a video. Subscribers (whoever has subscribed) get notified. New subscribers arrive without the channel knowing. Old ones leave without the channel knowing.

## Problem (without Observer)

```cpp
class Stock {
    double price_;
    EmailAlerter* email_;
    SmsAlerter*   sms_;
    PriceLogger*  logger_;
public:
    void setPrice(double p) {
        price_ = p;
        email_->onPriceChange(price_);   // hard-coded
        sms_->onPriceChange(price_);     // hard-coded
        logger_->onPriceChange(price_);  // hard-coded
    }
};
```

Want to add a fourth listener (a metrics service)? Edit `Stock`. Violates **OCP**. `Stock` now depends on three concrete classes for *side effects unrelated to its core job* — violates **SRP**.

## Solution

```cpp
class IPriceObserver {
public:
    virtual ~IPriceObserver() = default;
    virtual void onPriceChange(const std::string& symbol, double price) = 0;
};

class Stock {
    std::string                       symbol_;
    double                            price_ = 0;
    std::vector<IPriceObserver*>      observers_;
public:
    explicit Stock(std::string s) : symbol_(std::move(s)) {}

    void subscribe(IPriceObserver* o)   { observers_.push_back(o); }
    void unsubscribe(IPriceObserver* o) {
        observers_.erase(std::remove(observers_.begin(), observers_.end(), o),
                         observers_.end());
    }

    void setPrice(double p) {
        price_ = p;
        for (auto* o : observers_) o->onPriceChange(symbol_, price_);
    }
};
```

`Stock` now depends only on the `IPriceObserver` interface. Concrete observers can be added or removed at runtime.

## Class diagram

```mermaid
classDiagram
    class Subject {
        -observers : List~Observer~
        +subscribe(o)
        +unsubscribe(o)
        +notify()
    }
    class Observer {
        <<interface>>
        +update(state)
    }
    class ConcreteSubject {
        -state
        +setState(s)
    }
    class ConcreteObserverA
    class ConcreteObserverB

    Subject <|-- ConcreteSubject
    Observer <|.. ConcreteObserverA
    Observer <|.. ConcreteObserverB
    ConcreteSubject --> Observer : notifies
```

## Sequence diagram

```mermaid
sequenceDiagram
    participant Client
    participant Stock
    participant EmailAlert
    participant SmsAlert
    Client->>Stock: subscribe(EmailAlert)
    Client->>Stock: subscribe(SmsAlert)
    Client->>Stock: setPrice(105)
    Stock->>EmailAlert: onPriceChange("AAPL", 105)
    Stock->>SmsAlert:   onPriceChange("AAPL", 105)
```

## Push vs pull

There are two flavors of "what does the observer get?"

- **Push** — the subject hands the observer all relevant data: `o->onPriceChange(symbol, price);`. Simple. Works when the data is small and uniform.
- **Pull** — the subject just signals "something changed"; the observer queries back: `o->onChange(this);` and the observer calls `subject->getPrice()`. Useful when different observers want different data.

Most production systems use push for cheap data and pull for expensive or polymorphic data.

## When to use Observer

- A change in one object must be reflected in many others
- The set of dependents is dynamic (added/removed at runtime)
- The dependents shouldn't know about each other
- You're building events, notifications, audit logs, real-time dashboards

## When NOT to use Observer

- There is exactly one dependent and there always will be — direct call is simpler
- The notification is part of a transaction that must succeed atomically (Observer's "fire-and-fan-out" doesn't have transactions)
- You need ordered, durable delivery — that's a real message queue (Kafka), not in-process Observer

## Pros and cons

Pros:

- Loose coupling — subject knows only the observer interface
- New observers added without touching the subject (OCP)
- Dynamic add/remove at runtime
- Maps naturally to event-driven thinking

Cons:

- Notification order is not guaranteed unless you make it so
- Memory-leak / dangling-pointer risk: a subject keeps a raw pointer to an observer that might be destroyed
- Cascading notifications can become hard to debug ("why did this cell update?")
- Synchronous fan-out can starve the subject if observers are slow

## Memory & lifetime gotchas

In C++ specifically:

- Use `std::weak_ptr<IObserver>` if observers can outlive or under-live the subject — the subject upgrades to `shared_ptr` only at notification time.
- Always provide an `unsubscribe` method, and *call it* in the observer's destructor.
- Don't subscribe yourself in your own constructor body if `*this` isn't fully initialized.

## Pattern collisions

- **vs Mediator** — Mediator centralizes communication between many peers; Observer is one-to-many broadcast.
- **vs Pub/Sub bus** — Pub/Sub typically uses a *broker* (the bus); Observer is direct subject-to-observer with no broker.
- **vs Callback** — A single registered callback is a degenerate Observer (one observer, one event).

## Common interview follow-ups

- **"How would you make this thread-safe?"** → Mutex around `subscribe / unsubscribe / notify`. For high throughput, copy-on-write the observer list.
- **"What if an observer's update throws?"** → Catch and continue, or escalate, or unsubscribe-on-failure. Document the policy.
- **"How would you support priorities?"** → Sort the list, or use multiple queues per priority.
- **"How would you add async delivery?"** → Push events onto a per-observer queue; observer thread drains its queue.
- **"How is this different from Pub/Sub?"** → Pub/Sub has a broker; Observer is direct.

## Code

See [`observer.cpp`](observer.cpp) — a stock ticker with email and SMS observers, demonstrating subscribe / unsubscribe / notify and a thread-safety variant.

## Practice

See [`practice.md`](practice.md).

---

Continue to [State →](../06_state/README.md)
