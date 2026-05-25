# Template Method

> Define the skeleton of an algorithm in an operation, deferring some steps to subclasses. Template Method lets subclasses redefine certain steps of an algorithm without changing the algorithm's structure.

**Interview frequency:** Medium-high. Used wherever a process has fixed phases with varying details (data export, order processing, parsing, document rendering).

---

## Intent

You have an algorithm with a fixed *sequence of steps* but the *content of some steps* differs by variant. Instead of duplicating the whole algorithm and changing 2 lines, you write the algorithm once in a base class and let subclasses fill in the steps.

It is **DRY for algorithms.**

## Real-world analogy

Making any caffeinated beverage:

```
1. Boil water       (same)
2. Brew the thing   (DIFFERS — coffee grinds, tea leaves)
3. Pour into cup    (same)
4. Add condiments   (DIFFERS — milk+sugar, lemon+honey)
```

Steps 1 and 3 are identical for coffee and tea. The skeleton lives once; only steps 2 and 4 vary.

## Class diagram

```mermaid
classDiagram
    class CaffeineBeverage {
        <<abstract>>
        +prepare() final
        #boilWater()
        #brew()*
        #pourIntoCup()
        #addCondiments()*
    }
    class Coffee {
        +brew()
        +addCondiments()
    }
    class Tea {
        +brew()
        +addCondiments()
    }
    CaffeineBeverage <|-- Coffee
    CaffeineBeverage <|-- Tea
```

(`*` = pure-virtual; subclasses must implement.)

## Solution

```cpp
class CaffeineBeverage {
public:
    // The template method: NOT virtual. The skeleton is fixed.
    void prepare() {
        boilWater();
        brew();
        pourIntoCup();
        addCondiments();
    }
    virtual ~CaffeineBeverage() = default;

protected:
    void boilWater()    { std::cout << "boiling water\n"; }
    void pourIntoCup()  { std::cout << "pouring into cup\n"; }

    virtual void brew() = 0;
    virtual void addCondiments() = 0;
};

class Coffee : public CaffeineBeverage {
protected:
    void brew()         override { std::cout << "dripping coffee\n"; }
    void addCondiments()override { std::cout << "adding milk, sugar\n"; }
};

class Tea : public CaffeineBeverage {
protected:
    void brew()         override { std::cout << "steeping tea\n"; }
    void addCondiments()override { std::cout << "adding lemon\n"; }
};
```

`prepare()` is the template method. `boilWater()` and `pourIntoCup()` are concrete (shared). `brew()` and `addCondiments()` are abstract (varying).

## Key technique: the template method must be non-virtual

Make `prepare()` non-virtual (or `final` in C++11+). The whole point of Template Method is that the *algorithm skeleton is fixed*. If subclasses can override the skeleton, you've lost the contract.

```cpp
void prepare() final;   // <-- locked
```

## "Hooks" — optional steps

Subclasses sometimes want to skip or insert behavior. Add a virtual method with a default empty/false body — a *hook*:

```cpp
class CaffeineBeverage {
public:
    void prepare() final {
        boilWater();
        brew();
        pourIntoCup();
        if (wantsCondiments()) addCondiments();
    }
protected:
    virtual bool wantsCondiments() { return true; }   // hook with default
    // ...
};

class BlackCoffee : public Coffee {
protected:
    bool wantsCondiments() override { return false; }
};
```

Hooks are cleaner than subclasses passing flags up to the base.

## When to use Template Method

- Multiple variants of the same algorithm differ in only a few steps
- You want to enforce that the algorithm runs in a specific order
- You're factoring out duplicate code from sibling classes that share a structure
- You want subclasses to customize behavior at well-defined extension points

Common LLD uses:

- Data exporter (`fetch -> filter -> format -> write`); only `format` varies
- Order processor (`validate -> reserveStock -> charge -> ship -> notify`)
- Parser (`tokenize -> parse -> validate -> emit`)
- Document renderer

## When NOT to use Template Method

- Only one variant exists — premature abstraction
- The varying steps are completely orthogonal — Strategy is better
- Composition over inheritance is preferred — consider Strategy with multiple injection points

## Pros and cons

Pros:

- Removes algorithmic duplication
- Algorithm structure is enforced (not bypassable from subclasses)
- Hooks let subclasses customize without breaking the skeleton
- Subclasses focus on the *interesting* parts

Cons:

- Inheritance-based (some teams prefer composition)
- Subclasses are tightly coupled to the base class's contract
- The base class must anticipate which steps will vary; getting that wrong means refactoring
- Can lead to deep inheritance trees if used as the only design tool

## Pattern collisions

- **vs Strategy** — Strategy uses *composition* (a swappable object). Template Method uses *inheritance* (subclass overrides). For one varying step, Strategy is cleaner. For three coordinated varying steps, Template Method's inheritance hierarchy can be more cohesive.
- **vs Factory Method** — Factory Method *is* a use of Template Method: it's a virtual method whose result the base class uses. The names overlap.
- **vs Decorator** — Decorator wraps to add behavior. Template Method *fills in* gaps inside an existing skeleton.

## Common interview follow-ups

- **"How do you prevent subclasses from changing the algorithm order?"** → Mark the template method `final`.
- **"What if I want to share two skeletons?"** → Two base classes — multiple inheritance — or refactor to Strategy.
- **"Why not just use Strategy?"** → If the *steps* are interrelated and have shared helper code, Template Method's base class can host it cleanly. If steps are independent and orthogonal, Strategy is cleaner.
- **"How do you test the base class?"** → A test-only subclass that fills the abstract steps with assertions.

## Code

See [`template.cpp`](template.cpp) for a `CaffeineBeverage` and a `DataExporter` (CSV vs JSON) example with a hook.

## Practice

See [`practice.md`](practice.md).

---

End of Day 2 behavioral block. Continue to [Structural Patterns →](../../04_structural/README.md).
