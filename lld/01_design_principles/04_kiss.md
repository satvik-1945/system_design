# KISS — Keep It Simple, Stupid

> "Make things as simple as possible, but no simpler." — attributed to Einstein

KISS is the principle that says **a simpler design is almost always better than a clever one**, even if the clever one is shorter, more elegant, or technically more impressive.

## The principle

Given two designs that solve the same problem:

- the one that a new engineer can read and modify *without help* wins
- the one with fewer moving parts wins
- the one that uses fewer features of the language wins
- the one with the more boring data structures wins

Cleverness is a tax on every future reader.

## A KISS violation

### Bad: clever, dense, write-once-read-never

```cpp
auto bucketize = [](auto&& xs, auto&& f) {
    return std::accumulate(xs.begin(), xs.end(),
        std::map<std::invoke_result_t<decltype(f), decltype(*xs.begin())>,
                 std::vector<std::decay_t<decltype(*xs.begin())>>>{},
        [&](auto&& acc, auto&& x) {
            acc[f(x)].push_back(x);
            return std::move(acc);
        });
};
```

This works. It is also unreadable. The next engineer to touch it will rewrite it from scratch — *after* spending an hour figuring out what it does.

### Good: a plain function

```cpp
template <typename T, typename KeyFn>
std::map<std::invoke_result_t<KeyFn, T>, std::vector<T>>
groupBy(const std::vector<T>& xs, KeyFn keyFn) {
    std::map<std::invoke_result_t<KeyFn, T>, std::vector<T>> result;
    for (const T& x : xs) {
        result[keyFn(x)].push_back(x);
    }
    return result;
}
```

Same complexity. Same correctness. A junior reads it once and is done. See [`code/kiss_example.cpp`](code/kiss_example.cpp).

## "But it's only one line" is not a virtue

Conciseness is not simplicity. A single chain of nested ternaries, lambdas, and `auto`s can be one line of code and an hour of reading. Three named variables across five lines beat that every time.

## Two flavors of complexity

When KISS warns against complexity, it warns against two different kinds:

- **Essential complexity** — the problem itself is hard. There is no escape; you must work through it.
- **Accidental complexity** — complexity *we* introduced through cleverness, premature abstraction, or trendy techniques.

KISS says: ruthlessly cut accidental complexity. Don't pretend you can cut essential complexity — but don't *add* to it.

## KISS in the LLD interview

This is the most common rookie mistake we see in LLD prep:

- a parking lot with 7 design patterns
- a tic-tac-toe game with a `MoveCommand` history that supports undo, redo, and replay
- an ATM with a configurable workflow engine

The interviewer doesn't grade you on patterns-per-minute. They grade you on whether the design solves the problem cleanly.

A senior candidate uses *fewer* patterns than a junior, by a factor of 2 or 3. They use the right ones, and they justify them out loud. *That* is what scores high.

## KISS interplay with OCP, DRY, and YAGNI

KISS overlaps with all three:

- **vs OCP** — building extension points adds complexity. Only do it where the rule of three applies.
- **vs DRY** — extracting a "shared" helper that hides logic across two unrelated callers can make code harder to read. Sometimes a little duplication is simpler.
- **vs YAGNI** — a near-twin. YAGNI says "don't add unneeded features." KISS says "even when you do add things, prefer the simple shape."

Hierarchy of defaults: **KISS first → YAGNI second → DRY third → OCP fourth.** Reach for the more elaborate principles only when the simpler ones don't suffice.

## A KISS checklist before submitting a PR

1. If a new hire read this file in isolation, would they understand it in 5 minutes?
2. Could I delete a layer / class / abstraction without losing real behavior?
3. Am I using the simplest data structure that works? (a `vector` instead of a custom intrusive list)
4. Am I using language features for showing off? (template metaprogramming where a `for` loop would do)

## "As simple as possible, but no simpler"

The Einstein quote has a tail. KISS doesn't mean *trivialize* the design. A real concurrent system needs a real concurrency story; you can't pretend it doesn't. KISS means: don't use a distributed event bus where a function call would do, and don't use template metaprogramming where a virtual function would do.

---

## Interview-grade soundbites

- **"Let me start with the simplest design that meets the requirements; we can always add a layer if a use case demands it."**
- **"I could use a Visitor here but it would be over-engineering for two operations. I'll use a switch statement and refactor if it grows."**
- **"This is the simplest design I can defend. Where would you like to take it?"**

---

## End of Chapter 1

You now have the four design principles that show up in every chapter for the rest of the course. Continue to [Chapter 2 — Creational Patterns](../02_creational/README.md).
