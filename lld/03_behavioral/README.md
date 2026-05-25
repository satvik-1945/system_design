# Chapter 3 — Behavioral Design Patterns

> "Creational patterns build the cast. Structural patterns build the set. Behavioral patterns are the script."

Behavioral patterns are about **how objects collaborate**. They answer questions like:

- "How do I swap an algorithm at runtime?" → Strategy
- "How do I notify many listeners of one change?" → Observer
- "How do I encapsulate behavior that depends on internal state?" → State
- "How do I queue, schedule, undo, or replay actions?" → Command
- "How do I share an algorithm skeleton across subclasses?" → Template Method
- "How do I traverse a collection without exposing its internals?" → Iterator
- "How do I keep N peers from referring to each other directly?" → Mediator
- "How do I pass a request through a series of handlers?" → Chain of Responsibility
- "How do I add operations to a class hierarchy without editing it?" → Visitor
- "How do I take a snapshot and restore an object's state?" → Memento

## What we'll cover today (interview-first track)

These five carry ~80% of behavioral-pattern interview questions:

1. **[Strategy](01_strategy/README.md)** — runtime-swappable algorithms
2. **[Observer](02_observer/README.md)** — pub/sub
3. **[State](06_state/README.md)** — state machines (Elevator, ATM, Vending Machine all use this)
4. **[Command](04_command/README.md)** — encapsulated requests
5. **[Template Method](07_template/README.md)** — algorithm skeleton with overridable steps

The remaining five — Iterator, Mediator, Chain of Responsibility, Visitor, Memento — are covered in the post-interview portion of this chapter.

## How they relate

```mermaid
flowchart TD
    Coll["I need objects to collaborate"]
    Coll --> Q1{"What kind of<br/>collaboration?"}
    Q1 -- "swap one step of an algorithm" --> Strategy
    Q1 -- "object X must react when Y changes" --> Observer
    Q1 -- "behavior depends on a state machine" --> State
    Q1 -- "encapsulate a request as an object" --> Command
    Q1 -- "fixed skeleton, varying steps" --> Template["Template Method"]
    Q1 -- "traverse a collection" --> Iterator
    Q1 -- "many peers, no direct refs" --> Mediator
    Q1 -- "pass request along handlers" --> Chain["Chain of<br/>Responsibility"]
    Q1 -- "add ops to existing types" --> Visitor
    Q1 -- "snapshot/restore" --> Memento
```

## Pattern collisions inside this chapter

These three are the trap question that gets candidates every interview:

- **Strategy** swaps the *how* of one operation. The object stays the same shape; the algorithm changes.
- **State** swaps the *what* the object is currently doing. The object's internal mode changes; many operations behave differently as a group.
- **Command** turns *one request* into an object so it can be queued, undone, or replayed.

Memorize these three definitions verbatim. They get tested.

---

Continue to [Strategy →](01_strategy/README.md)
