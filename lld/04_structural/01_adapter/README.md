# Adapter

> Convert the interface of a class into another interface clients expect. Adapter lets classes work together that couldn't otherwise because of incompatible interfaces.

**Interview frequency:** High. Asked when prompts include legacy systems, third-party APIs, or "two systems that don't speak the same protocol."

---

## Intent

You have:

- a **target** interface that your client code expects
- an **adaptee** — an existing class with a different (but logically equivalent) interface

You want to plug the adaptee in without modifying the client code or the adaptee. **Adapter** is the small wrapper class in between that translates calls.

## Real-world analogy

A travel power adapter. Your laptop charger has US prongs. The wall in India has different sockets. The travel adapter doesn't change the laptop or the wall — it sits between them and translates physical interfaces.

## Problem

```cpp
// Target interface our client speaks
class IPaymentGateway {
public:
    virtual ~IPaymentGateway() = default;
    virtual void charge(double amountInRupees, const std::string& accountId) = 0;
};

// Adaptee: a third-party SDK we cannot modify
class StripeApi {
public:
    void makePayment(int    cents,        // expects cents, not rupees
                     const  char* token,  // expects a token, not an account id
                     const  char* currency) {
        std::cout << "[Stripe] " << cents << "c " << currency
                  << " -> token " << token << '\n';
    }
};
```

The client expects `IPaymentGateway::charge(rupees, accountId)`, but Stripe wants `(cents, token, currency)`. We need to translate:

- rupees → cents (×100, swap currency)
- accountId → token (lookup)

## Solution: an Adapter

```cpp
class StripeAdapter : public IPaymentGateway {
    StripeApi& stripe_;
    std::map<std::string, std::string> tokenByAccount_;
public:
    StripeAdapter(StripeApi& s, std::map<std::string, std::string> t)
        : stripe_(s), tokenByAccount_(std::move(t)) {}

    void charge(double amountInRupees, const std::string& accountId) override {
        int cents = static_cast<int>(amountInRupees * 100);   // INR -> paise
        const std::string& token = tokenByAccount_.at(accountId);
        stripe_.makePayment(cents, token.c_str(), "INR");
    }
};
```

The client now uses `IPaymentGateway`. Tomorrow, if you add a `RazorpayAdapter`, the client doesn't change.

## Class diagram

```mermaid
classDiagram
    class IPaymentGateway {
        <<interface>>
        +charge(amount, accountId)
    }
    class StripeApi {
        +makePayment(cents, token, currency)
    }
    class StripeAdapter {
        -stripe : StripeApi
        +charge(amount, accountId)
    }
    class Client

    Client --> IPaymentGateway
    IPaymentGateway <|.. StripeAdapter
    StripeAdapter --> StripeApi : adapts
```

## Two flavors

### Object Adapter (composition — preferred in C++)

The adapter *holds* a reference/pointer to the adaptee. Used above. Works even when you can't modify the adaptee.

### Class Adapter (multiple inheritance)

The adapter *inherits* from both the target interface and the adaptee.

```cpp
class StripeAdapter : public IPaymentGateway, private StripeApi {
public:
    void charge(double amount, const std::string& acc) override {
        makePayment(static_cast<int>(amount * 100), acc.c_str(), "INR");
    }
};
```

Less common. Requires the adaptee to be inheritable (not `final`). Object adapter is more flexible.

## When to use Adapter

- A third-party library has the wrong interface
- A legacy class you can't modify needs to plug into new code
- You want to unify many "shape-different but role-equivalent" classes (Stripe, PayPal, Razorpay) under one interface
- You're integrating two systems with different protocols / data formats

## When NOT to use Adapter

- The adaptee already implements the target interface — no need
- You're doing this on every method everywhere — that's a sign you should refactor the target interface itself
- You need significant *new* behavior, not just translation — that's Decorator or Facade territory

## Pros and cons

Pros:

- Reuses existing classes without modifying them (Open/Closed)
- The client depends only on the target interface (DIP)
- Multiple adapters give you a uniform API across vendors
- Single Responsibility — translation lives in one place

Cons:

- One more class
- The adapter often does some "lookup" (token by accountId above) — where does that data come from? Adds complexity.
- Performance overhead if many translations happen on a hot path

## Pattern collisions

- **vs Facade** — Facade wraps a *complex subsystem* (many classes) behind a *simpler* interface. Adapter wraps *one class* to *match* an existing target interface.
- **vs Decorator** — Decorator wraps an object to *add behavior* without changing its interface. Adapter wraps to *change* the interface.
- **vs Bridge** — Adapter is *retrofit* for existing incompatible code. Bridge is *upfront* design separating abstraction from implementation.

## Common interview follow-ups

- **"What if the adaptee has more methods than your target?"** → Adapter only translates the ones you need. The rest are simply not exposed.
- **"What if conversion is lossy (e.g., the SDK doesn't support a feature)?"** → Throw a clear exception, or document that the adapter degrades gracefully.
- **"What if you have 5 payment vendors?"** → 5 adapters, all implementing `IPaymentGateway`. The client uses a Factory or DI to choose.
- **"What about async?"** → If the adaptee is async and the target is sync (or vice versa), the adapter must handle the impedance mismatch — promise/future, callback bridging.

## Code

See [`adapter.cpp`](adapter.cpp) for an `IPaymentGateway` adapted to the imaginary `StripeApi`, plus a `MediaPlayer` adapter that lets a legacy MP3 player understand MP4 and VLC files.

## Practice

See [`practice.md`](practice.md).

---

Continue to [Decorator →](../04_decorator/README.md)
