# Mediator

> Define an object that encapsulates how a set of objects interact. Mediator promotes loose coupling by keeping objects from referring to each other explicitly.

**Interview frequency:** Medium. Comes up in chat-room, air-traffic-control, and form-validation prompts.

---

## Intent

When N peers all need to communicate, the naive approach gives you N(N−1) connections — every peer has a pointer to every other. **Mediator** centralizes communication so every peer talks only to the mediator.

## Real-world analogy

Air-traffic control. Pilots don't call each other. They call ATC. ATC tells each pilot what to do.

## Class diagram

```mermaid
classDiagram
    class Mediator {
        <<interface>>
        +notify(sender, event)
    }
    class ChatRoom
    class User {
        -mediator : Mediator
        +send(msg)
        +receive(from, msg)
    }
    Mediator <|.. ChatRoom
    User --> Mediator
```

## When to use

- Many peers, none of which should know each other's concrete types
- Coordination logic is scattered across peers — concentrate it
- Adding a peer would otherwise require N edits

## Pattern collisions

- **vs Observer** — Observer is one-to-many notifications. Mediator is many-to-many coordination.
- **vs Facade** — Facade hides a subsystem from outside callers. Mediator coordinates peers inside a system.

## Code

See [`mediator.cpp`](mediator.cpp) for a chat-room mediator.
