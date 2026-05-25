# Mastering Low-Level Design (LLD) in C++

> A practical, interview-focused course that takes you from raw OOP to confidently designing real-world systems on a whiteboard in 45 minutes.

This course is built the way a senior software architect would teach it to a colleague preparing for a Big-Tech LLD round: **principles first, then the patterns that solve real problems, then full multi-file system designs** with the trade-offs called out. Every example is runnable C++17. Every diagram is editable Mermaid. Every chapter ends with the kind of follow-up questions interviewers actually ask.

---

## Who this is for

- Engineers preparing for an LLD / Object-Oriented Design interview round
- Backend / SDE-2 / SDE-3 candidates targeting FAANG, fintech, or product companies
- Self-taught developers who can write code but freeze when asked to *design*
- Anyone who has read "Head First Design Patterns" and still can't tell **Strategy** from **State**

If you can write a class, a `for` loop, and a `unique_ptr` in C++, you have everything you need.

---

## What makes this course different

- **Interview-first ordering.** The first three days cover the 70% of material that shows up in 90% of LLD rounds.
- **Bad code first.** Every pattern starts with the broken design it is meant to fix, so you understand *why* it exists, not just *what* it looks like.
- **Pattern collisions.** Strategy vs State vs Command. Decorator vs Proxy vs Adapter. Factory vs Abstract Factory vs Builder. We go through the trap questions head-on.
- **Real systems, not toys.** The interview-problem chapters are full multi-file projects: Parking Lot, Elevator, Splitwise, ATM, Chess. With state diagrams. With concurrency call-outs. With graceful follow-up answers.
- **One template per chapter** so the course stays cohesive end-to-end.

---

## Course map

```
00. Introduction to LLD                       what it is, how to approach it, interview tips
01. Design Principles                         SOLID, DRY, YAGNI, KISS
02. Creational Patterns                       Singleton, Factory, Abstract Factory, Builder, Prototype
03. Behavioral Patterns                       Strategy, Observer, Iterator, Command, Mediator,
                                              State, Template, Chain of Responsibility, Visitor, Memento
04. Structural Patterns                       Adapter, Composite, Facade, Decorator, Bridge, Proxy, Flyweight
05. Classic LLD Interview Problems            Parking Lot, Elevator, Splitwise, ATM, Vending Machine,
                                              Tic-Tac-Toe, Chess, Snake & Food, Inventory, Car Rental,
                                              File System, Logging System
```

Browse the full syllabus at [lld/](lld/).

---

## The 3-day fast track (interview in 72 hours? Start here.)

If you have a real interview coming up, follow this exact order. It is sequenced so each day's content unlocks the next.

### Day 1 — Foundations (4–5 hours)

You cannot do LLD without these. Skipping is the #1 reason candidates fail.

1. [Introduction to LLD](lld/00_introduction/README.md) — what LLD is, the 6-step interview approach, time budgeting in a 60-minute round
2. [Design Principles](lld/01_design_principles/README.md) — SOLID, DRY, YAGNI, KISS with bad-code → good-code C++ for every principle
3. [Creational Patterns intro](lld/02_creational/README.md)
4. [Singleton](lld/02_creational/01_singleton/README.md) — the only pattern asked by name in 90% of interviews
5. [Factory Method](lld/02_creational/02_factory/README.md)
6. [Builder](lld/02_creational/04_builder/README.md)

### Day 2 — Patterns most likely to appear (5–6 hours)

These patterns power 80% of the model answers in interview-problem chapters.

1. [Behavioral intro](lld/03_behavioral/README.md)
2. [Strategy](lld/03_behavioral/01_strategy/README.md)
3. [Observer](lld/03_behavioral/02_observer/README.md)
4. [State](lld/03_behavioral/06_state/README.md) — used in Elevator, ATM, Vending Machine
5. [Command](lld/03_behavioral/04_command/README.md)
6. [Template Method](lld/03_behavioral/07_template/README.md)
7. [Structural intro](lld/04_structural/README.md)
8. [Decorator](lld/04_structural/04_decorator/README.md)
9. [Adapter](lld/04_structural/01_adapter/README.md)
10. [Facade](lld/04_structural/03_facade/README.md)

### Day 3 — Classic LLD problems (6–8 hours)

This is the actual interview. Read the approach template *first* — it is the script you should follow live.

1. [Approach template](lld/05_interview_problems/00_approach_template.md) — your reusable interview script
2. [Parking Lot](lld/05_interview_problems/01_parking_lot/README.md) — the most-asked LLD problem in history
3. [Elevator System](lld/05_interview_problems/02_elevator_system/README.md)
4. [Splitwise](lld/05_interview_problems/03_splitwise/README.md)
5. [ATM Machine](lld/05_interview_problems/04_atm_machine/README.md)
6. [Vending Machine](lld/05_interview_problems/05_vending_machine/README.md)
7. [Tic-Tac-Toe](lld/05_interview_problems/06_tic_tac_toe/README.md)
8. [Chess Game](lld/05_interview_problems/07_chess_game/README.md)

---

## Post-interview / full course content

After the interview, finish the rest of the patterns and problems. They round out the course into a complete, sellable curriculum.

- Creational: Abstract Factory, Prototype
- Behavioral: Iterator, Mediator, Chain of Responsibility, Visitor, Memento
- Structural: Composite, Bridge, Proxy, Flyweight
- Problems: Snake & Food, Inventory Management, Car Rental, File System, Logging System

---

## How each chapter is laid out

Every pattern chapter has the same shape:

- `README.md` — intent, real-world analogy, problem (with a bad-code C++ snippet), Mermaid class diagram, full solution explanation, when to use, when **not** to use, pros & cons, pattern collisions, FAANG frequency
- `*.cpp` — runnable C++ implementation. Comments explain *why*, not what.
- `practice.md` — 3–5 practice problems plus the follow-up questions interviewers ask

Every interview-problem chapter has the same shape:

- `README.md` — problem statement, clarifying questions to ask the interviewer, functional & non-functional requirements, core entities, Mermaid class + state diagrams, design-decision call-outs, code walkthrough, common follow-ups
- Multiple `.cpp` / `.hpp` files under the same folder
- `Makefile` so you can `cd` into the folder and run `make`

---

## Building and running the code

See [BUILD.md](BUILD.md). The short version: every standalone example compiles with

```bash
g++ -std=c++17 -O2 -Wall path/to/file.cpp -o out && ./out
```

Multi-file problems ship with a per-folder `Makefile`.

---

## How to study (if you are not in an interview crunch)

1. Read the chapter's `README.md` slowly. Stop at the bad-code section and ask: *what would I do here?*
2. Read the `.cpp` file end-to-end without running it.
3. Close the file. Re-implement it from memory. This is where 80% of the learning happens.
4. Run your version. Compare to the reference.
5. Do at least 2 of the practice problems in `practice.md`.
6. Move on only when you can explain the pattern out loud in 60 seconds, including one trade-off.

---

## License

MIT. Use it, fork it, teach it.
