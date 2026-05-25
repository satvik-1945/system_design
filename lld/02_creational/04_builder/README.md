# Builder

> Separate the construction of a complex object from its representation, so that the same construction process can create different representations.

**Interview frequency:** Medium overall, but very high for problems with many optional fields (Pizza, HTTP request, SQL query, Vehicle).

---

## Intent

Some objects have many fields, of which only a few are required and the rest are optional. C++ gives you two miserable options:

1. A constructor with 14 parameters — half of them defaulted, all of them positional, easy to mismatch.
2. A no-arg constructor + 14 setters — but now you can construct an *invalid* object and use it before configuration is complete.

Builder fixes both. You assemble the object step by step in a fluent way, then call `build()` to get an immutable, validated object.

## Real-world analogy

Ordering a pizza at a build-your-own counter. You start with a base, add toppings one at a time, choose crust, choose size — when you say "done," the staff hands you a single, complete pizza. You never see a "half-built pizza" object.

## The problem (without Builder)

```cpp
struct HttpRequest {
    std::string method, url;
    std::map<std::string, std::string> headers;
    std::string body;
    int timeoutMs;
    bool followRedirects;
    int maxRedirects;
    bool verifyTls;
    // ... 6 more fields
};

// caller writes this nightmare:
HttpRequest r {
    "POST", "https://api.example.com/orders", {{"Authorization", "..."}}, "{...}",
    5000, true, 5, true /* and 6 more positional args */
};
```

What is the 5th argument? You can't tell without looking at the struct definition. Mix up two `bool`s and you have a silent bug.

## The solution

```cpp
auto req = HttpRequestBuilder()
    .method("POST")
    .url("https://api.example.com/orders")
    .header("Authorization", "Bearer ...")
    .body(R"({"item":"book"})")
    .timeoutMs(5000)
    .followRedirects(true)
    .build();
```

Each step is named. Order doesn't matter. Optional fields can be skipped. Validation happens in `build()`. The resulting `HttpRequest` is immutable.

## Class diagram

```mermaid
classDiagram
    class HttpRequest {
        -method
        -url
        -headers
        -body
        -timeoutMs
    }
    class HttpRequestBuilder {
        -req : HttpRequest
        +method(s) HttpRequestBuilder
        +url(s) HttpRequestBuilder
        +header(k, v) HttpRequestBuilder
        +body(s) HttpRequestBuilder
        +timeoutMs(n) HttpRequestBuilder
        +build() HttpRequest
    }
    HttpRequestBuilder ..> HttpRequest : creates
```

## Variants

### 1. Plain Builder (most common)

The builder is a separate class. It accumulates state and produces the product on `build()`. Used for products with many optional fields.

### 2. Fluent Builder (the C++/Java idiom)

Each setter returns `*this` so you can chain calls. This is what you see in 95% of real code. The variant in `builder.cpp` and the class diagram above.

### 3. Director (the GoF version)

A `Director` class encapsulates a *construction recipe*, calling builder methods in a specific order to build a particular variant.

```cpp
class CarBuilder { /* fluent */ };

class CarDirector {
    CarBuilder& b_;
public:
    explicit CarDirector(CarBuilder& b) : b_(b) {}
    void buildSportsCar() { b_.engine("V8").wheels(4).turbo(true); }
    void buildSedan()     { b_.engine("V4").wheels(4).turbo(false); }
};
```

The director is useful when the same builder is used to produce several "common variants." Often it's overkill — call the builder methods directly.

### 4. Inner-class Builder (Java idiom, also valid in C++)

The builder is a static nested class of the product. Tightens cohesion: changing the product also touches its builder, in one file.

## When to use Builder

- The product has more than ~4 fields, especially with many optional ones
- You want construction validation centralized in `build()`
- You want the constructed object to be immutable
- You want **named arguments** (C++ doesn't have them natively)
- You want different representations from the same steps (e.g., XML and JSON outputs)

## When NOT to use Builder

- The product has 1–3 fields. Just use a constructor (KISS).
- The construction logic is trivial.
- The object is mutable by design.

## Pros and cons

Pros:

- Makes complex construction readable
- Validates only at `build()`, so half-built objects can't escape
- Same building steps can produce different representations
- Combines well with **immutable** product types
- Fluent style is friendly to IDE autocomplete

Cons:

- Doubles the type count (`Foo` + `FooBuilder`)
- For small products, it's overkill
- The product class often has to friend the builder to expose private setters

## Pattern collisions

- **vs Factory** — Factory builds in *one shot*. Builder builds *step by step*. Factory needs you to know the type up front; Builder lets you discover the configuration as you go.
- **vs Constructor with default args** — defaults work for 1–3 optional args. Beyond that, default args become positional confusion.
- **vs Prototype** — Builder constructs from scratch. Prototype clones from an existing instance.

## Common interview follow-ups

- **"Why not just default arguments?"** → readable up to ~3; beyond that, callers must memorize parameter order.
- **"How do you make the product immutable?"** → make all fields `const`, friend the builder, only the builder can mutate before `build()`.
- **"Should `build()` be callable multiple times?"** → opinion-based. Ours says *yes* (idempotent), unless build moves state. Document the choice.
- **"What if some required fields are missing?"** → throw inside `build()` with a clear message. That's the validation point.

## Code

See [`builder.cpp`](builder.cpp) for a Pizza builder and an HttpRequest builder, both fluent.

## Practice

See [`practice.md`](practice.md).

---

End of Day 1. You've covered the foundations, four design principles, and the three most-asked creational patterns. Continue tomorrow with [behavioral patterns →](../../03_behavioral/README.md).
