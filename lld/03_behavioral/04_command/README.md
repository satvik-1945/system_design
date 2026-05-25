# Command

> Encapsulate a request as an object, thereby letting you parameterize clients with different requests, queue or log requests, and support undoable operations.

**Interview frequency:** High in problems involving undo (text editor), scheduling (job queue), remote control / IoT, and game replays.

---

## Intent

Take an action like "turn on the light," and treat *the action itself* as a first-class object. Now you can:

- pass it around (parameterize a client with a request)
- queue it (job queue, scheduler)
- log it (audit trail)
- undo it (`undo()`)
- replay it (game replay, debugger)

## Real-world analogy

A restaurant order ticket. The waiter doesn't go back into the kitchen with a verbal "make pasta with no garlic." They write it on a ticket. The ticket can be queued, prioritized, redirected to a different chef, archived after service. The order is an *object*.

## Problem (without Command)

```cpp
class RemoteControl {
    Light  light_;
    Stereo stereo_;
    Fan    fan_;
public:
    void onLight()   { light_.turnOn(); }
    void offLight()  { light_.turnOff(); }
    void onStereo()  { stereo_.turnOn(); }
    void offStereo() { stereo_.turnOff(); }
    // every device adds two methods. No undo. No queueing.
};
```

`RemoteControl` is hardcoded to every device. Adding a new device edits this class. No undo, queueing, or scheduling without rewriting.

## Solution

```cpp
class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual void undo()    = 0;
};

class LightOnCommand : public Command {
    Light& light_;
public:
    explicit LightOnCommand(Light& l) : light_(l) {}
    void execute() override { light_.turnOn(); }
    void undo()    override { light_.turnOff(); }
};

class RemoteControl {
    std::vector<std::unique_ptr<Command>> slots_;
    std::stack<Command*>                  history_;
public:
    void setSlot(size_t i, std::unique_ptr<Command> c) { /* ... */ }
    void press(size_t i) {
        slots_[i]->execute();
        history_.push(slots_[i].get());
    }
    void undoLast() {
        if (!history_.empty()) {
            history_.top()->undo();
            history_.pop();
        }
    }
};
```

`RemoteControl` doesn't know what `Light` or `Stereo` is. It just executes commands. Adding `Fan` is a new `FanOnCommand`; the remote stays the same.

## Class diagram

```mermaid
classDiagram
    class Command {
        <<interface>>
        +execute()
        +undo()
    }
    class LightOnCommand
    class StereoOnCommand
    class Light {
        +turnOn()
        +turnOff()
    }
    class RemoteControl {
        -slots
        -history
        +press(i)
        +undoLast()
    }

    Command <|.. LightOnCommand
    Command <|.. StereoOnCommand
    LightOnCommand --> Light : receiver
    RemoteControl --> Command : invokes
```

## The four roles in a Command system

- **Command** — the abstract interface (`execute()`, `undo()`)
- **Concrete Command** — one specific request (`LightOnCommand`)
- **Receiver** — the object that actually does the work (`Light`)
- **Invoker** — the thing that holds and triggers commands (`RemoteControl`, scheduler, queue)

In an interview, name these four when sketching the design.

## When to use Command

- You need **undo** (text editor, paint app, transactional UI)
- You need to **queue** requests (job queue, task scheduler)
- You need to **log/audit/replay** (financial systems, game replay, debugging tools)
- You want to **parameterize** behavior (button → command, hotkey → command)
- You want **macros** — composite commands that batch primitives

## When NOT to use Command

- The action is a one-liner used in one place
- You don't need any of: undo, queueing, logging, parameterization
- The action has multiple, varied return types — Command's uniform interface won't fit naturally

## Pros and cons

Pros:

- Decouples the *invoker* from the *receiver*
- Supports undo / redo by design (with `undo()`)
- Commands can be queued, scheduled, retried, persisted, replayed
- Easy to compose (Macro = list of commands)
- Each command is testable in isolation

Cons:

- More classes (one per action)
- Undo correctness requires storing pre-state somewhere (memento-style)
- `std::function` can replace simple commands more concisely if you don't need undo

## Macro Command (the Composite trick)

```cpp
class MacroCommand : public Command {
    std::vector<std::unique_ptr<Command>> cmds_;
public:
    void add(std::unique_ptr<Command> c) { cmds_.push_back(std::move(c)); }
    void execute() override { for (auto& c : cmds_) c->execute(); }
    void undo()    override { for (auto it = cmds_.rbegin(); it != cmds_.rend(); ++it) (*it)->undo(); }
};
```

A "Movie Mode" button might run: dim the lights, lower the screen, turn on the projector — as one undoable macro.

## Pattern collisions

- **vs Strategy** — Strategy varies one *step* of an algorithm. Command encapsulates a *whole request* with an `execute()` method.
- **vs `std::function`** — A `std::function<void()>` is a degenerate command (no undo, no metadata). Use it when undo isn't needed.
- **vs Memento** — Memento captures *state* for restore. Command captures *operation* for replay. Often paired: a command stores a memento before executing.

## Common interview follow-ups

- **"How do you support redo?"** → Two stacks: undo and redo. Pop from undo, execute, push to redo.
- **"How do you persist commands?"** → Each command serializes to JSON; on replay, deserialize and call `execute()`. Useful for crash recovery.
- **"How do you implement transaction-like rollback if a macro half-fails?"** → Track which sub-commands succeeded; undo them in reverse on failure.
- **"How do you bound memory for the undo stack?"** → Cap at N items; oldest gets dropped (and its undo state is lost).
- **"What if a command doesn't have a clean undo?"** → Either store the entire pre-state, or make it non-undoable and document it.

## Code

See [`command.cpp`](command.cpp) for a remote-control example with undo, plus a macro command.

## Practice

See [`practice.md`](practice.md).

---

Continue to [Template Method →](../07_template/README.md)
