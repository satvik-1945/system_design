# Chapter 2 — Creational Design Patterns

> "When the *act of creating an object* is the hard part, you need a creational pattern."

Creational patterns are about **how objects come into existence**. They answer questions like:

- "Should there be exactly one of this thing?" → Singleton
- "Which subclass do I instantiate?" → Factory Method
- "How do I create families of related objects together?" → Abstract Factory
- "How do I construct an object that has 14 optional parameters?" → Builder
- "How do I copy an object that's expensive to build?" → Prototype

If your interviewer says "**how do you ensure there's only one parking lot**" or "**how do you decide whether to build a `Car` or a `Truck`**" — the answer lives in this chapter.

## Why creational patterns at all?

When code says `auto x = new Foo();`, you're hard-coding three things:

1. **The exact class** to instantiate
2. **The exact constructor arguments**
3. **The exact lifetime** (caller now owns it)

Every one of those couples your code to a decision that may need to vary later. Creational patterns push those decisions behind an interface so the caller doesn't have to know.

## The five creational patterns at a glance

| Pattern              | One-liner                                                              | When you reach for it                                       |
| -------------------- | ---------------------------------------------------------------------- | ----------------------------------------------------------- |
| **Singleton**        | exactly one instance, globally accessible                              | configuration, registries, loggers                          |
| **Factory Method**   | a method whose subclasses decide which concrete class to instantiate   | "I have a `Notification`, but is it Email/SMS/Push?"        |
| **Abstract Factory** | a family of factory methods producing related products                 | building UI kits where Button + Checkbox must match (Mac vs Windows) |
| **Builder**          | step-by-step construction of a complex object                          | objects with many optional fields (Pizza, HTTP request)     |
| **Prototype**        | copy an existing instance instead of constructing a fresh one          | objects costly to build (graphs, simulations)               |

## How they relate to each other

```mermaid
flowchart TD
    Need["I need to create an object"]
    Need --> Once{"Should there be<br/>only one?"}
    Once -- yes --> Singleton
    Once -- no --> Many{"Are there many<br/>variations?"}
    Many -- "yes, swappable subclass" --> Factory["Factory Method"]
    Many -- "yes, families that match" --> AbsFactory["Abstract Factory"]
    Many -- "no, but it has many<br/>optional parameters" --> Builder
    Many -- "no, but it's expensive<br/>to construct" --> Prototype
```

## What we'll cover today (interview-first track)

If you're on the 3-day plan, you only need three of these for now:

- **[Singleton](01_singleton/README.md)** — asked by name in 90% of LLD rounds
- **[Factory Method](02_factory/README.md)** — used in almost every interview problem
- **[Builder](04_builder/README.md)** — turns "constructor with 12 args" interview questions into clean code

[Abstract Factory](03_abstract_factory/README.md) and [Prototype](05_prototype/README.md) are covered in the post-interview chapters.

## Interview frequency

Based on our scrape of recent interview reports (Glassdoor, levels.fyi):

- **Singleton** — appears explicitly in ~90% of LLD problems (logger, config, parking lot itself)
- **Factory** — appears in ~70%
- **Builder** — appears in ~30% (rises to 60%+ for problems like Pizza, HTTP request, Database query)
- **Abstract Factory** — ~10%
- **Prototype** — ~5%

That's why Day 1 is the first three.

---

Continue to [Singleton →](01_singleton/README.md)
