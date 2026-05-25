# Builder — practice problems

## Problem 1 — SQL query builder

Build a `SqlQueryBuilder` that produces strings like
`SELECT a, b FROM users WHERE id = 5 ORDER BY name LIMIT 10`. Methods: `select(cols...)`, `from(table)`, `where(condition)`, `orderBy(col)`, `limit(n)`. Make `SELECT` and `FROM` required; everything else optional.

## Problem 2 — Email message builder

Build an immutable `Email` (to, cc, bcc, subject, body, attachments). `to` is required; everything else optional. Validation in `build()`.

## Problem 3 — User profile builder with conditional defaults

A `UserBuilder` that picks `country = "IN"` if `phoneNumber` starts with "+91", else `country = "US"`. Where does this defaulting belong — builder or product?

## Problem 4 — Builder + Director

Add a `PizzaDirector` to `builder.cpp` with two recipes: `buildVeggie()` and `buildMargherita()`. When is the director worth it?

## Problem 5 — Telescoping vs. Builder

Take a class with **8 constructor parameters, 3 of which are required**. Write three versions:

1. one giant constructor with defaults
2. telescoping constructors (each forwarding to the next)
3. Builder

Which version is most readable at the call site? Most readable at the definition site? Most maintainable when a 9th parameter is added next month?

---

## Common interview follow-ups

| Question                                                    | Answer                                                                                    |
| ----------------------------------------------------------- | ----------------------------------------------------------------------------------------- |
| "Why not default arguments?"                                | They're positional, fragile beyond ~3, can't validate combinations.                        |
| "Should `build()` be reusable?"                             | If yes, `build()` returns by value and leaves the builder usable; document this clearly.   |
| "Why is the builder a separate class instead of a method on the product?" | Keeps the product immutable. The builder is the only thing that can mutate.                |
| "When does Builder become Director?"                        | When the same building steps repeat across the codebase — extract a recipe class.          |
| "What about Step Builder?"                                  | A typed-state builder where each method returns a *different* builder type, enforcing required-field order at compile time. Powerful, but verbose. |
