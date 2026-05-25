# Facade

> Provide a unified interface to a set of interfaces in a subsystem. Facade defines a higher-level interface that makes the subsystem easier to use.

**Interview frequency:** Medium. Comes up when prompts have many subsystems (boot a computer, place an e-commerce order, run a CI pipeline).

---

## Intent

Some subsystems are inherently complicated — multiple classes, ordering rules, state. Most callers don't want all that complexity. They want one method that does the right thing.

Facade is a class with a small number of high-level methods that orchestrates the subsystem internally. It does not replace the subsystem — power users can still reach in directly.

## Real-world analogy

The receptionist at a hotel. You want to *check in*. Internally that means: identify your reservation, assign a room, verify your card, charge a deposit, dispatch the bellhop, generate the keycard. You don't speak to six different departments — you say "checking in" to the receptionist, and they orchestrate everything.

## Problem

```cpp
// Subsystem: subsystems for booting a computer
class CPU    { public: void freeze(); void jump(long pos); void execute(); };
class Memory { public: void load(long pos, std::vector<char> data); };
class HardDrive { public: std::vector<char> read(long lba, int size); };

// A caller who wants to "boot a computer" must know all three:
void boot() {
    CPU       cpu;
    Memory    mem;
    HardDrive hd;

    cpu.freeze();
    auto bootSector = hd.read(0, 512);
    mem.load(0x7C00, bootSector);
    cpu.jump(0x7C00);
    cpu.execute();
}
```

Every caller now memorizes the boot sequence. If hardware changes, every caller breaks. The orchestration is duplicated.

## Solution

```cpp
class Computer {                          // Facade
    CPU cpu_;
    Memory mem_;
    HardDrive hd_;
public:
    void start() {
        cpu_.freeze();
        auto bootSector = hd_.read(0, 512);
        mem_.load(0x7C00, bootSector);
        cpu_.jump(0x7C00);
        cpu_.execute();
    }
};

// caller:
Computer().start();
```

The orchestration lives in one place. Callers don't know about CPU/Memory/HardDrive. Power users can still construct CPU directly if they need to.

## Class diagram

```mermaid
classDiagram
    class Computer {
        -cpu : CPU
        -mem : Memory
        -hd : HardDrive
        +start()
    }
    class CPU {
        +freeze()
        +jump(pos)
        +execute()
    }
    class Memory {
        +load(pos, data)
    }
    class HardDrive {
        +read(lba, size)
    }
    Client --> Computer
    Computer --> CPU
    Computer --> Memory
    Computer --> HardDrive
```

## When to use Facade

- A subsystem is complex and most callers want only common workflows
- You want to *hide* legacy or third-party complexity behind a stable interface
- You want to *layer* a system: callers see the facade; only specialists open the lid
- You're integrating multiple services into a coherent operation (place order = inventory + payment + shipping + email)

## When NOT to use Facade

- The subsystem is small (1–2 classes) — direct calls are fine
- Callers genuinely need access to the underlying classes — hiding hurts
- The "facade" is just *renaming* one method on one class — that's not a facade

## Pros and cons

Pros:

- Simplifies usage for the common case
- Hides the subsystem so it can change internally without breaking callers
- One place to add cross-cutting concerns (logging, transactions)
- Helpful seam for unit-testing higher-level workflows

Cons:

- Risk of becoming a god class — too many high-level methods, all subsystems passing through
- A facade that's just method-renaming is dead weight
- Can mask poor subsystem design rather than fix it

## Pattern collisions

- **vs Adapter** — Adapter changes *one* class's interface to *match* a target. Facade introduces a *new* simpler interface for *many* classes.
- **vs Proxy** — Proxy is one-to-one with its target. Facade fronts many.
- **vs Mediator** — Mediator coordinates *peers* who would otherwise know each other. Facade *hides* a subsystem from a *client* outside it.

## Common interview follow-ups

- **"What if the facade gets too big?"** → Split into multiple facades by use case (e.g., `OrderingFacade`, `ReportingFacade`, `AdminFacade`).
- **"Can callers reach the underlying classes?"** → Usually yes. Facade is a convenience, not a hard wall. You can make subsystem classes internal/private if you want enforcement.
- **"How does this differ from a service object?"** → They're often the same in practice. "Facade" emphasizes the *hiding* role; "service" emphasizes the *capability*.
- **"How do you prevent it becoming a god class?"** → Make sure the facade orchestrates and *delegates*; it shouldn't have business logic. Keep it thin.

## Code

See [`facade.cpp`](facade.cpp) — a `Computer::start()` facade and an `EcommerceCheckout` facade that orchestrates inventory, payment, shipping, and email.

## Practice

See [`practice.md`](practice.md).

---

End of Day 2. You now have the 5 most-used behavioral patterns and the 3 most-used structural patterns. Continue with [Day 3 — interview problems →](../../05_interview_problems/00_approach_template.md).
