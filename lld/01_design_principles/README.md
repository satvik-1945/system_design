# Chapter 1 — Design Principles

> "Patterns are tactics. Principles are strategy. Memorize the patterns and you will fail. Internalize the principles and you will design things you have never seen before."

Design patterns are the *what*. Design principles are the *why*. Every pattern in chapters 2–4 exists to enforce one or more of the principles in this chapter. Read this chapter once carefully, then come back to it whenever a chapter says "this satisfies OCP" or "this is just DIP applied to factories."

## Contents

- [01_solid.md](01_solid.md) — **SOLID** (5 principles, the spine of OOP)
- [02_dry.md](02_dry.md) — **Don't Repeat Yourself**
- [03_yagni.md](03_yagni.md) — **You Aren't Gonna Need It**
- [04_kiss.md](04_kiss.md) — **Keep It Simple, Stupid**

Runnable code examples for every principle live in [`code/`](code/).

## How to study this chapter

These principles are easy to *say* and hard to *use*. After you finish each principle:

1. Read the bad-code example.
2. Cover the good-code example with your hand.
3. Ask yourself: *which principle does this break, and how would I fix it?*
4. Then look at the good-code answer.

If you can spot the violation before reading the fix, you've internalized the principle. If you can only repeat the definition, you haven't.

## Why these principles, why now

In an LLD interview the interviewer cannot directly grade "is this candidate a good designer?" They grade *proxy signals*. The biggest proxies are:

- "Did the candidate name principles by their initials (SRP, OCP, DIP) when justifying a choice?"
- "Did they refuse to add complexity that wasn't needed (YAGNI)?"
- "Did they avoid duplicating logic (DRY) without prematurely abstracting?"

These four files give you the vocabulary.

## The principles in one breath each

- **SRP** — One reason to change. Every class does one thing.
- **OCP** — Open for extension, closed for modification. Add subclasses, don't edit existing classes.
- **LSP** — Subtypes must be drop-in replacements. If `Square` extends `Rectangle` and breaks behavior, you've violated LSP.
- **ISP** — Many small interfaces beat one fat one. Don't force clients to depend on methods they don't use.
- **DIP** — Depend on abstractions, not concretes. High-level modules shouldn't import low-level ones directly.
- **DRY** — Each piece of knowledge has one home in the system.
- **YAGNI** — Don't add a feature, abstraction, or layer until you have a concrete reason.
- **KISS** — Two simple classes beat one clever class.

You should be able to recite these without looking, in any order, after Day 1.
