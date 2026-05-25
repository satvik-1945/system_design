# Factory — practice problems

## Problem 1 — Shape factory

Implement a `ShapeFactory` that creates `Circle`, `Square`, `Triangle` based on a string. Add a method `area()` on the base `Shape`. Print all areas.

## Problem 2 — Document parser factory

Given file extensions `.json`, `.xml`, `.csv`, return a `Parser` instance whose `parse(text)` produces a uniform `Document` object. Use Simple Factory.

## Problem 3 — Vehicle factory with config

A `VehicleFactory` reads a config map `{"type": "car", "wheels": 4, "color": "red"}` and constructs the right `Vehicle` subclass with the right values. Where does the validation logic belong — factory or constructor?

## Problem 4 — Plugin-style logger sink factory

Build a `LogSinkFactory` where third-party libraries can register new sinks (`FileSink`, `KafkaSink`, `S3Sink`) at startup *without editing the factory*. Use the Registered Factory variant.

## Problem 5 — Factory + Singleton

The factory itself should exist exactly once (registered factories often do). Combine the registered factory from problem 4 with a Meyers' singleton. What testability problem does this introduce?

---

## Common interview follow-ups

| Question                                                      | Answer                                                                                          |
| ------------------------------------------------------------- | ----------------------------------------------------------------------------------------------- |
| "How would you add a new notification type without changing the factory?" | Registered Factory — register at startup, not by editing the `if`-cascade.        |
| "Is this Factory Method or Abstract Factory?"                 | Factory Method creates ONE product. Abstract Factory creates a FAMILY of related products.       |
| "Why not just use a constructor?"                             | A constructor can't return a different concrete type, can't be polymorphic, can't be named.       |
| "How do you handle invalid input?"                            | Throw a typed exception, or return `std::optional<unique_ptr<T>>`.                                |
| "What's the relationship between Factory and DI?"             | DI containers are essentially registered factories with a lifecycle policy.                       |
