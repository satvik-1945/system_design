# Chapter 0 — Introduction to Low-Level Design

> "High-level design tells you *which boxes exist*. Low-level design tells you *what the boxes are made of*."

This is the chapter you should read first, even if you skip everything else. It establishes the vocabulary, the mental model, and — most importantly — the **6-step procedure** you will repeat in every interview-problem chapter and in every real interview.

---

## 1. What is Low-Level Design?

**Low-Level Design (LLD)** is the activity of translating a system's requirements into the *classes, objects, methods, attributes, and relationships* that an engineer can directly type into a code editor.

It sits between two other concerns:

```mermaid
flowchart LR
    Requirements --> HLD["High-Level Design<br/>(services, databases, queues, APIs)"]
    HLD --> LLD["Low-Level Design<br/>(classes, methods, relationships)"]
    LLD --> Code["Implementation<br/>(actual code)"]
```

| Aspect            | High-Level Design (HLD)              | Low-Level Design (LLD)                       |
| ----------------- | ------------------------------------ | -------------------------------------------- |
| Granularity       | services, components, data stores    | classes, methods, attributes                 |
| Diagrams          | architecture diagrams, sequence      | class diagrams, state diagrams, sequence     |
| Concerns          | scalability, availability, latency   | extensibility, testability, readability      |
| Output            | "we'll use Kafka and a SQL DB"       | "`Order` has a `paymentStrategy` field"      |
| Tools             | block diagrams, ER diagrams          | UML, Mermaid, code                           |

In an LLD interview round you will be asked to:

1. Take a fuzzy real-world problem ("design a parking lot")
2. Identify the entities and their responsibilities
3. Draw a class diagram with relationships and key methods
4. Write working code for a few of the most interesting classes
5. Defend your design under follow-up questions

The bar is **not** "write the perfect system." The bar is "demonstrate that you think in objects, not in scripts."

---

## 2. Why does LLD matter?

Three reasons, in increasing order of importance.

1. **It is a hiring filter.** Every product company with a senior bar (FAANG, Atlassian, Stripe, Uber, fintechs) screens for LLD because OOP design ability does not show up on a LeetCode rating.
2. **It is the daily work of an SDE-2/3.** Once you stop being a code monkey, ~40% of your real job is partitioning a feature into well-shaped classes that future-you can extend without rewriting.
3. **Bad LLD compounds.** A small bad decision in a class hierarchy ("I'll just put the discount logic in the `Order` class for now") metastasizes into ten thousand-line god classes within two years. LLD is the one skill that prevents that.

---

## 3. The 6-step approach (your interview script)

This is the most important section of the entire course. **Memorize this.** When the interviewer says "Design X," you say:

> "Great. Before I start designing, can I take 2 minutes to clarify requirements?"

…and then you walk through these six steps **out loud**, in this order.

### Step 1 — Clarify requirements (4–6 min)

You are checking three things:

- **Functional requirements** ("what should it *do*?")
- **Non-functional requirements** ("how *fast / scalable / available*?")
- **Scope boundaries** ("what is out of scope?")

For a parking lot, that looks like:

- "Are there multiple floors?"
- "Do we have multiple vehicle sizes — bike, car, truck?"
- "Do we charge for parking? Is pricing flat or by hour?"
- "Do we need to handle reservations? Or just walk-ins?"
- "Single parking lot or multiple? Single-threaded or concurrent?"

**Pro tip:** Always state your assumptions out loud and write them on the whiteboard. If the interviewer says "let's also handle electric-vehicle charging," you have not lost time — you have *gained* the most valuable signal in the interview.

### Step 2 — Identify the actors (2 min)

Who interacts with the system? Externally-facing actors usually become entry points / facades / commands.

For a parking lot: `Customer`, `Attendant`, `Admin`, `PaymentProcessor` (external system).

### Step 3 — Identify the core entities (5 min)

These are the **nouns** in your problem statement. Underline every noun. Then ruthlessly merge synonyms and drop anything that is just an attribute of something else.

Parking lot example: `ParkingLot`, `Floor`, `ParkingSpot`, `Vehicle`, `Ticket`, `Payment`, `EntryGate`, `ExitGate`, `DisplayBoard`.

### Step 4 — Define relationships and behavior (8–10 min)

For each entity, ask:

- What does it *own*? (composition / aggregation)
- What does it *know about*? (association)
- What does it *inherit from* or *implement*? (generalization)
- What does it *do*? (responsibilities, then methods)

Draw the class diagram on the whiteboard. Use solid diamonds for composition, hollow for aggregation, arrows for inheritance.

```mermaid
classDiagram
    class ParkingLot {
        -List~Floor~ floors
        +parkVehicle(Vehicle) Ticket
        +unparkVehicle(Ticket) Payment
    }
    class Floor {
        -List~ParkingSpot~ spots
        +findFreeSpot(VehicleType) ParkingSpot
    }
    ParkingLot "1" *-- "many" Floor
    Floor "1" *-- "many" ParkingSpot
```

### Step 5 — Apply patterns and principles (5 min)

This is where senior signal happens. Out loud, name the patterns you would use and *why*:

- "I'll use **Strategy** for pricing because flat-rate, hourly, and weekday/weekend pricing are interchangeable."
- "I'll use **Singleton** for `ParkingLot` because there's only one in the system."
- "I'll use **State** for `ParkingSpot` so transitions between FREE / OCCUPIED / RESERVED are explicit."

Cite SOLID where relevant. ("Putting pricing in a strategy keeps `ParkingLot` closed for modification but open for new pricing schemes — OCP.")

### Step 6 — Write code for the interesting bits (15–20 min)

You will not have time to code the whole system. Pick the 2–3 classes that demonstrate the most insight:

- The strategy interface and one concrete strategy
- The state machine for `ParkingSpot`
- The `parkVehicle` flow

**Stub the rest** with class signatures only. The interviewer cares about the design choices, not whether you wrote a working `getter`.

### Time budgeting (60-minute round)

```
0:00–0:06   Clarify requirements (Step 1)
0:06–0:08   Actors (Step 2)
0:08–0:13   Entities (Step 3)
0:13–0:23   Relationships + class diagram (Step 4)
0:23–0:28   Patterns + principles (Step 5)
0:28–0:48   Code (Step 6)
0:48–0:60   Follow-ups, edge cases, scaling discussion
```

If you blow past 0:13 still arguing about whether bikes belong in their own class, you are losing.

---

## 4. UML cheat sheet (just enough to draw fast)

You don't need full UML. Five symbols carry 95% of LLD interviews.

```mermaid
classDiagram
    class Animal {
        <<abstract>>
        +eat() void
    }
    class Dog
    class Owner
    class Engine
    class Wheel
    class Car

    Animal <|-- Dog : inheritance
    Owner --> Dog : association
    Car *-- Engine : composition (engine dies with car)
    Car o-- Wheel : aggregation (wheel survives)
```

| Symbol           | Meaning            | Example                                   |
| ---------------- | ------------------ | ----------------------------------------- |
| Hollow triangle  | Inheritance        | `Dog` extends `Animal`                    |
| Solid arrow      | Association        | `Owner` has a reference to `Dog`          |
| Solid diamond    | Composition        | `Car` *owns* `Engine`; same lifetime      |
| Hollow diamond   | Aggregation        | `Car` *uses* `Wheel`; independent lifetime|
| `<<interface>>`  | Pure abstract type | a Java/C# interface or C++ pure-virtual   |

In C++ specifically:

- **Composition** is usually a member by value or `unique_ptr`.
- **Aggregation** is usually a raw pointer or `shared_ptr` not owned by the parent.
- **Association** is a reference / pointer with no ownership semantics.

---

## 5. Interview tips that actually move the needle

The advice below is specifically for an LLD round. Some of it is the opposite of what you'd do for a coding round.

### Talk first, code second

Coding rounds reward "code now, optimize later." LLD rounds **punish** that. The interviewer is grading whether you can *think in objects out loud*. If you start typing in the first 5 minutes, you have signaled "I am a junior."

### Ask about scale before classes

"Will this run on one server or distributed?" changes whether `ParkingLot` should be a singleton or a service identified by ID. Ask once, up front.

### Push back politely on under-specified prompts

The interviewer **wants** you to ask. "Should we support EV charging?" is the same caliber of question they're internally asking themselves. Asking it scores points.

### Use interfaces, not concrete classes, in your relationships

`PaymentProcessor` should be a pure-virtual class with concrete `CashProcessor` and `CardProcessor` implementations. Always. This is the single fastest way to demonstrate **D**ependency-Inversion fluency.

### Name your patterns as you use them

Don't just write the code for Strategy. Say "I'll use **Strategy here**." Interviewers grade on a rubric and "candidate identified pattern by name" is usually a checkbox.

### Don't gold-plate

Adding 14 patterns to a tic-tac-toe game is a junior move. Use the patterns the problem actually needs. **YAGNI.** (Chapter 1 covers this.)

### Always ask "what if we add X?"

At the end of your design, *you* propose the extension. "If we wanted to add EV charging, I would add an `EVSpot` subclass and a new pricing strategy. The rest of the system wouldn't change because of OCP." This is a free senior signal you can hand yourself.

### Concurrency is a red flag if you ignore it

In any system with multiple users and shared state (parking lot, elevator, splitwise), the interviewer is *waiting* for you to mention thread-safety. You don't need to implement it; you just need to point at the data structure that needs a mutex and explain why.

### Trade-offs, not absolutes

Never say "Singleton is bad." Say "Singleton is convenient here because there's only one parking lot, but it makes unit testing harder because we can't easily inject a mock — for production code, I'd consider DI."

---

## 6. Common interviewer follow-ups (and how to answer)

| Follow-up                                         | What they're testing                  | The answer                                                                                                  |
| ------------------------------------------------- | ------------------------------------- | ----------------------------------------------------------------------------------------------------------- |
| "Now make it thread-safe."                        | concurrency awareness                 | Identify the shared mutable state, wrap with `std::mutex`, mention finer-grained alternatives.              |
| "Now scale it to 1000 parking lots."              | aggregation + service boundary        | Introduce a `ParkingLotManager`/registry; `ParkingLot` is no longer a singleton.                            |
| "How would you add electric-vehicle charging?"    | OCP / extensibility                   | New `EVSpot` subclass, new `EVPricingStrategy`. Existing classes don't change.                              |
| "Walk me through what happens when X breaks."     | failure thinking                      | Talk through retries, timeouts, idempotency, transactional boundaries.                                      |
| "Is this code unit-testable as written?"          | testability / dependency injection    | Identify any hardcoded dependencies, propose constructor injection.                                          |
| "What if the pricing rules change every month?"   | strategy pattern, configuration       | Strategy + a config-driven factory; rules become data, not code.                                            |

---

## 7. What you should be able to do after Chapter 0

- Recite the 6-step approach without looking
- Identify entities, actors, and relationships from a fuzzy prompt
- Draw a UML class diagram with the five symbols above
- Explain the difference between association, aggregation, and composition in one breath each

When you can do all four, move on to [Chapter 1: Design Principles](../01_design_principles/README.md).

---

## Practice

Before moving on, try this exercise — closed book, on paper, 15 minutes:

> Design a coffee shop ordering system.

Write down: clarifying questions, actors, 5–7 entities, the class diagram, and **one** pattern you would use plus why. Don't write code. Just the structure.

You're ready when your output looks like a smaller version of one of the chapters in [`05_interview_problems/`](../05_interview_problems/).
