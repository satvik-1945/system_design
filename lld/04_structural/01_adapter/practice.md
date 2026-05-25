# Adapter — practice problems

## Problem 1 — Logger adapter
You have a `MyApi::ILogger` interface (`info`, `warn`, `error`). A vendor library uses `spdlog::Logger` with `log(Level, fmt, ...)`. Write the adapter.

## Problem 2 — JSON / XML adapter
A legacy `XmlReport` class produces XML strings. Your new system needs JSON. Write a `JsonReportAdapter` that takes an `XmlReport` and exposes `getJson()`.

## Problem 3 — Iterator adapter
You have a custom container `RingBuffer<T>` with `next()` and `done()`. Adapt it to the standard C++ iterator protocol so it works with `std::for_each`.

## Problem 4 — Two-way adapter
You want code on side A (which uses interface `IFoo`) and code on side B (which uses interface `IBar`) to interoperate. Build a single class that adapts in both directions.

## Problem 5 — Async-to-sync adapter
A vendor SDK exposes `void chargeAsync(amount, callback)`. Your codebase wants a synchronous `bool charge(amount)`. Adapt using `std::promise` / `std::future`.

---

## Common interview follow-ups

| Question                                       | Answer                                                                                       |
| ---------------------------------------------- | -------------------------------------------------------------------------------------------- |
| "Adapter vs Facade?"                           | Adapter changes interface of *one* class to *match* a target. Facade simplifies *many* classes behind a *new* interface. |
| "What if the adaptee is async?"                | Async-to-sync via `future`/`promise`; sync-to-async via thread or executor.                  |
| "What if you have 5 vendors?"                  | 5 adapters, factory selects which one. Client speaks only the target interface.              |
| "Where does configuration data go?"            | Inject via the adapter's constructor — keeps it testable and avoids hidden globals.          |
| "Can adapters compose?"                        | Yes — but if you find yourself stacking adapters, refactor the target interface.             |
