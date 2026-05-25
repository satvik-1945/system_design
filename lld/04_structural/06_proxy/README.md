# Proxy

> Provide a surrogate or placeholder for another object to control access to it.

**Interview frequency:** Medium. Asked for caching, lazy loading, access control, remote calls.

---

## Intent

A Proxy looks identical to the real object — same interface — but adds *access control* of some kind:

- **Virtual Proxy** — lazy initialization (load when first used)
- **Protection Proxy** — access control / authorization
- **Caching Proxy** — return cached results when fresh
- **Remote Proxy** — calls travel across a network
- **Logging Proxy** — log every call

The client doesn't know it's talking to a proxy.

## Class diagram

```mermaid
classDiagram
    class IService {
        <<interface>>
        +request()
    }
    class RealService
    class Proxy {
        -real : RealService
        +request()
    }
    Client --> IService
    IService <|.. RealService
    IService <|.. Proxy
    Proxy --> RealService
```

## Pattern collisions

- **vs Decorator** — Both wrap. Decorator *adds behavior*; Proxy *controls access*. Same shape, different intent.
- **vs Adapter** — Adapter changes the interface. Proxy preserves it.
- **vs Facade** — Facade simplifies a subsystem. Proxy stands in for one object.

## Code

See [`proxy.cpp`](proxy.cpp) — virtual + protection + caching proxies.
