# Chapter 4 — Structural Design Patterns

> "Structural patterns are how objects compose into larger structures while keeping the structures flexible."

Where behavioral patterns are about *interactions*, structural patterns are about *composition*. They answer:

- "I have an old class with the wrong interface — how do I plug it in?" → **Adapter**
- "I want to add behavior to an object at runtime, without subclassing every variant." → **Decorator**
- "I want one entry point that hides a tangle of subsystems." → **Facade**
- "I want a single class to represent a tree of itself." → **Composite**
- "I want to decouple an abstraction from its implementation so they can vary independently." → **Bridge**
- "I want a stand-in for an object that controls access to it." → **Proxy**
- "I have a million tiny objects with shared state — how do I save memory?" → **Flyweight**

## What we'll cover today (interview-first track)

1. **[Adapter](01_adapter/README.md)** — making old/foreign code fit a new interface
2. **[Decorator](04_decorator/README.md)** — adding cross-cutting behavior at runtime
3. **[Facade](03_facade/README.md)** — one simple entry point for a complex subsystem

The remaining four — Composite, Bridge, Proxy, Flyweight — are post-interview content.

## At-a-glance

| Pattern        | One-liner                                                    | Real-world analogy                                       |
| -------------- | ------------------------------------------------------------ | -------------------------------------------------------- |
| **Adapter**    | converts one interface into another                          | a power-plug adapter for traveling                       |
| **Decorator**  | wraps an object to add behavior                              | gift-wrapping a present                                  |
| **Facade**     | one simple front for many complicated parts                  | the receptionist hiding 30 internal departments          |
| **Composite**  | trees where leaves and branches share an interface           | a folder containing files *and* sub-folders              |
| **Bridge**     | separates abstraction from implementation                    | "TV remote" interface vs "what brand of TV" implementation |
| **Proxy**      | stand-in for an object (lazy, access-controlled, remote)     | a debit card stands in for your bank account             |
| **Flyweight**  | share fine-grained state to save memory                      | one font glyph object for every "A" on a page            |

## How they relate

```mermaid
flowchart TD
    Comp["I want to compose objects"]
    Comp --> Q1{"What kind of composition?"}
    Q1 -- "make incompatible interfaces fit" --> Adapter
    Q1 -- "wrap to add behavior" --> Decorator
    Q1 -- "hide subsystem complexity" --> Facade
    Q1 -- "tree of similar things" --> Composite
    Q1 -- "abstraction × implementation matrix" --> Bridge
    Q1 -- "control access (lazy, remote, secure)" --> Proxy
    Q1 -- "millions of tiny objects" --> Flyweight
```

## Pattern collisions inside this chapter

- **Decorator vs Proxy** — Both wrap an object. **Decorator adds behavior** (transparent, runtime-composable). **Proxy controls access** (auth, lazy load, remote, caching).
- **Adapter vs Facade** — **Adapter** changes the interface of *one* class to match a target. **Facade** wraps *many* subsystem classes behind a *simpler* interface.
- **Decorator vs Inheritance** — Decorator composes at runtime; inheritance composes at compile time. With N orthogonal options, decorator gives you `2^N` combinations; inheritance gives you `2^N` classes.

---

Continue to [Adapter →](01_adapter/README.md)
