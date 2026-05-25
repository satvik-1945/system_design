# Prototype — practice problems

## Problem 1 — Game enemies
Build `Goblin`, `Orc`, `Dragon` extending an `Enemy` prototype. Register pre-configured enemies in a registry; spawn them in waves by cloning.

## Problem 2 — Document templates
A `Document` with sections, headers, footers. Provide pre-configured templates: `LegalContract`, `OfferLetter`, `Invoice`. New instances start as a clone.

## Problem 3 — Deep vs shallow
Add a `std::vector<std::unique_ptr<Element>>` member. Show how default copy fails to compile (or copies wrong) and how a manual deep `clone()` fixes it.

## Problem 4 — Prototype + Factory
Combine Prototype with a Registered Factory: factory keys map to *prototype* instances. Callers `create(key)` and the factory clones internally.

---

## Common interview follow-ups

| Question                                         | Answer                                                                                  |
| ------------------------------------------------ | --------------------------------------------------------------------------------------- |
| "Deep or shallow copy?"                          | Almost always deep. Document and test.                                                    |
| "Prototype vs Factory?"                          | Factory builds fresh. Prototype copies an existing instance. Useful when construction is expensive or polymorphic. |
| "How do you handle owning resources?"            | `clone()` must explicitly handle file handles, sockets, etc. — usually re-acquire, not share. |
