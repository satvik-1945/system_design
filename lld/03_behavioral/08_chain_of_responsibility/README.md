# Chain of Responsibility

> Avoid coupling the sender of a request to its receiver by giving more than one object a chance to handle the request. Chain the receiving objects and pass the request along the chain until an object handles it.

**Interview frequency:** Medium. Asked for HTTP middleware, log levels, support tickets, ATM denomination dispensing.

---

## Intent

A request enters the chain. Each handler decides: "I handle it" (terminate) or "not me" (pass to the next). The chain is configurable — add, remove, reorder handlers without touching their classes.

## Class diagram

```mermaid
classDiagram
    class Handler {
        -next : Handler
        +setNext(h) Handler
        +handle(req)
    }
    class AuthHandler
    class RateLimitHandler
    class LoggingHandler
    Handler <|-- AuthHandler
    Handler <|-- RateLimitHandler
    Handler <|-- LoggingHandler
    Handler "1" o--> "0..1" Handler : next
```

## Solution

```cpp
class Handler {
protected:
    Handler* next_ = nullptr;
public:
    virtual ~Handler() = default;
    Handler* setNext(Handler* n) { next_ = n; return n; }
    virtual void handle(Request& r) {
        if (next_) next_->handle(r);
    }
};

class AuthHandler : public Handler {
public:
    void handle(Request& r) override {
        if (!r.hasToken()) { r.fail("no token"); return; }
        Handler::handle(r);
    }
};
class RateLimitHandler : public Handler {
public:
    void handle(Request& r) override {
        if (r.userOverLimit()) { r.fail("rate limited"); return; }
        Handler::handle(r);
    }
};
```

## When to use

- A request can be handled by one of many handlers, with rules about *which* one
- The set of handlers should be configurable / dynamic
- You want to log/audit each step

## Pattern collisions

- **vs Decorator** — Decorator always delegates; CoR can short-circuit.
- **vs Command** — Command is a single request object. CoR is a pipeline of handlers.

## Code

See [`chain.cpp`](chain.cpp).
