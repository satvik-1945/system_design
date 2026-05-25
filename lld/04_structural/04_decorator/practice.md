# Decorator — practice problems

## Problem 1 — Coffee shop
Build a `Beverage` interface with `description()` and `cost()`. Concrete: `Espresso`, `HouseBlend`. Decorators: `Milk`, `Mocha`, `Soy`, `Whip`. Verify a "double-mocha-soy-latte" composes correctly.

## Problem 2 — HTTP middleware
A `Handler::handle(Request) -> Response` interface. Decorators: `LoggingMiddleware`, `AuthMiddleware`, `RateLimitMiddleware`. Stack them on a `HelloHandler`.

## Problem 3 — Retry decorator
Wrap any `IService::call()` in a `RetryDecorator` that retries up to N times with exponential backoff on exceptions. Should retry be a Decorator or a Strategy? Discuss.

## Problem 4 — Cache decorator
Add `CachingDecorator` to problem 3's `IService`. Where is the trade-off line between Decorator and Proxy?

## Problem 5 — Compose with a Builder
Given 5 decorators, the user picks any subset in any order via a `MiddlewareBuilder`. Implement.

---

## Common interview follow-ups

| Question                                           | Answer                                                                                                  |
| -------------------------------------------------- | ------------------------------------------------------------------------------------------------------- |
| "Decorator vs Proxy?"                              | Decorator *adds behavior*; Proxy *controls access* (lazy, auth, remote, caching). Same shape, different intent. |
| "Decorator vs Inheritance?"                        | Composition > inheritance for orthogonal options. Inheritance = compile-time, decorator = runtime.       |
| "What if I need decorators in a specific order?"   | The construction order is the runtime order. Document it. Often a Builder sets it explicitly.            |
| "What's the cost?"                                 | One virtual call per layer. Negligible unless on a tight inner loop.                                     |
| "What if a decorator wants to short-circuit?"      | Cache decorator on hit doesn't call the wrapped object — fine. If short-circuiting is the *primary* goal, it's edging into Proxy or CoR territory. |
