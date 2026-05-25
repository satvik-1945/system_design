# Template Method — practice problems

## Problem 1 — Game loop
Implement an abstract `Game` with `initialize() -> startPlay() -> endPlay()`. Subclass for `Chess` and `Football`.

## Problem 2 — File processor with hook
A `FileProcessor` template: `open -> read -> [filter (hook)] -> write -> close`. Subclass for `LogProcessor` (filters errors only) and `RawCopyProcessor` (no filter).

## Problem 3 — Order workflow
Order: `validate -> reserveStock -> charge -> ship -> notify`. International orders override `charge` to add currency conversion. Domestic orders use the base.

## Problem 4 — Convert to Strategy
Take problem 3 and reimplement with Strategy (one strategy per varying step). Compare LOC, testability, and how clean it is to add a 6th step.

## Problem 5 — Hook everywhere
Every method in your `Game` is virtual with a default body. Discuss: is this still Template Method, or have you accidentally rebuilt the Visitor pattern?

---

## Common interview follow-ups

| Question                                       | Answer                                                                              |
| ---------------------------------------------- | ----------------------------------------------------------------------------------- |
| "How is this different from Strategy?"         | Inheritance vs composition. Strategy varies one swappable component; Template Method shares an algorithm skeleton. |
| "Why is the template method `final`?"          | The skeleton is the contract. Subclasses fill in steps but must not change the order. |
| "How do you avoid deep inheritance?"           | Refactor to Strategy. If 4 levels of inheritance appear, you've outgrown Template Method. |
| "Where do shared helpers go?"                  | Protected methods on the base class. Visible only to subclasses.                     |
| "What about extending with new optional steps?" | Add a new hook with an empty default body. Existing subclasses don't change.         |
