# Singleton — practice problems

## Problem 1 — Configuration manager

Build a `Config` singleton that loads `key=value` pairs from a file at first use. Add `get(key)` and `set(key, value)` methods. Discuss: does setting a key violate the spirit of Singleton? Should `Config` be immutable after load?

## Problem 2 — Logger with log levels

Extend the [`singleton.cpp`](singleton.cpp) `Logger` to support log levels (`DEBUG`, `INFO`, `WARN`, `ERROR`). Add a `setMinLevel(Level)` method. Should the level be a member, or a constructor argument loaded from `Config`?

## Problem 3 — Connection pool

A `ConnectionPool` singleton owns N database connections and hands them out via `acquire() → Connection*` and `release(Connection*)`. What concurrency primitives do you need? Why is this *not* the same as the Logger problem?

## Problem 4 — Counter without races

Write a `RequestCounter` singleton with an `increment()` method that is safe under heavy concurrent load. Compare three implementations:

1. `int + std::mutex`
2. `std::atomic<int>`
3. thread-local counters with periodic aggregation

Which scales best?

## Problem 5 — Make a singleton testable

You have a class `OrderService` that calls `Logger::getInstance()` directly inside `placeOrder()`. Refactor `OrderService` so its dependency on logging is *visible in its constructor signature*. Now you can inject a `MockLogger` for tests.

This problem is worth more than the others combined — it's the senior-vs-junior signal.

---

## Common interview follow-ups

| Question                                            | Answer                                                                                           |
| --------------------------------------------------- | ------------------------------------------------------------------------------------------------ |
| "Why are the copy constructor and `=` deleted?"     | Otherwise `Logger l = Logger::getInstance();` creates a second copy. Identity is destroyed.       |
| "Is Meyers' singleton thread-safe?"                 | Yes since C++11. Standard mandates thread-safe local-static init.                                 |
| "How do you reset it for unit tests?"               | You can't with Meyers'. Use `std::call_once` + a reset method, or refactor to DI.                 |
| "Singleton vs static class?"                        | Singleton has identity and state; static class is a namespace of free functions.                  |
| "What's the lifetime?"                              | Same as `main()`; destroyed in reverse order of construction at exit.                             |
| "What goes wrong with two singletons referencing each other?" | Order-of-destruction is unspecified across translation units → potential UAF at exit.   |
