# Command — practice problems

## Problem 1 — Text editor undo
Implement a `TextEditor` with `insert(pos, str)` and `delete(pos, len)`. Each operation is a Command with `execute` and `undo`. Support arbitrary undo depth.

## Problem 2 — Job queue
Build a `JobQueue` that takes `std::unique_ptr<Command>` and runs them on a background thread. Hooks for start/finish.

## Problem 3 — Replay
Persist executed commands to a file. On startup, read the log and replay (`execute()`) each in order. What invariants must be true for correct replay (idempotent execute, deterministic input)?

## Problem 4 — Smart-home macros
Build `MorningRoutine`, `MovieMode`, `LeaveHome` macros from primitive commands (lights, blinds, AC, music). Add the ability to *partially undo* if something fails halfway.

## Problem 5 — Command + Memento
Each `execute()` saves a memento of the receiver's pre-state. `undo()` restores from the memento. Compare with manually writing inverse operations — pros and cons.

---

## Common interview follow-ups

| Question                                              | Answer                                                                                  |
| ----------------------------------------------------- | --------------------------------------------------------------------------------------- |
| "How do you redo?"                                    | Second stack — pop from `undo`, execute, push onto `redo`.                                 |
| "How do you support an arbitrary number of receivers?" | Inject the receiver into the command's constructor. Same command type, different receivers. |
| "Should commands own their receivers?"                | No — usually the receiver outlives the command. Commands hold references.                  |
| "How does this differ from Strategy?"                 | Strategy varies one *step* of an algorithm. Command encapsulates a *whole request*.        |
| "What if a command needs to return a value?"          | Add a typed result on the command, or use a future/promise. Pure GoF Command is void.      |
