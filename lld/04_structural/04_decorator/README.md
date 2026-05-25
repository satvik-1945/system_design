# Decorator

> Attach additional responsibilities to an object dynamically. Decorators provide a flexible alternative to subclassing for extending functionality.

**Interview frequency:** Very high. Used for logging, caching, retry, rate-limiting, encryption, compression — anywhere you'd add a *layer* around an operation.

---

## Intent

You have a type `Component`. You want to add cross-cutting behavior — logging, caching, encryption, retry — to *any* concrete component, dynamically, in any combination, without exploding your class hierarchy.

Inheritance fights you here:

- 4 base components × 3 add-ons = 12 subclasses
- Adding a 4th add-on doubles your class count
- You can't combine add-ons at runtime

Decorator solves it with **composition**: each add-on is a wrapper that *contains* the underlying component and delegates to it, augmenting before/after.

## Real-world analogy

Wrapping a present. The gift inside is the same. You wrap it in paper. Then in another paper. Then a ribbon. Each layer adds something. The recipient still receives a gift; they unwrap layers.

## Problem (without Decorator)

```cpp
class IDataSource { public: virtual void writeData(const std::string&) = 0; virtual ~IDataSource() = default; };
class FileDataSource : public IDataSource { /* writes to file */ };

// Now we want encryption AND compression for some files. Without Decorator:
class EncryptedFileDataSource         : public IDataSource { /* file + encrypt */ };
class CompressedFileDataSource        : public IDataSource { /* file + compress */ };
class EncryptedCompressedFileDataSource : public IDataSource { /* file + encrypt + compress */ };
class CompressedEncryptedFileDataSource : public IDataSource { /* file + compress + encrypt */ };
// ... explosion ...
```

For 3 add-ons you'd need 8 classes. For 4, 16. And the order of operations is hard-coded.

## Solution

```cpp
class IDataSource {
public:
    virtual ~IDataSource() = default;
    virtual void writeData(const std::string& data) = 0;
};

class FileDataSource : public IDataSource {
public:
    void writeData(const std::string& data) override {
        std::cout << "[file write] " << data << '\n';
    }
};

// Base decorator: implements the interface, holds a wrapped Component.
class DataSourceDecorator : public IDataSource {
protected:
    std::unique_ptr<IDataSource> wrapped_;
public:
    explicit DataSourceDecorator(std::unique_ptr<IDataSource> w) : wrapped_(std::move(w)) {}
    void writeData(const std::string& data) override { wrapped_->writeData(data); }
};

class EncryptionDecorator : public DataSourceDecorator {
public:
    using DataSourceDecorator::DataSourceDecorator;
    void writeData(const std::string& data) override {
        DataSourceDecorator::writeData("ENC(" + data + ")");
    }
};

class CompressionDecorator : public DataSourceDecorator {
public:
    using DataSourceDecorator::DataSourceDecorator;
    void writeData(const std::string& data) override {
        DataSourceDecorator::writeData("ZIP(" + data + ")");
    }
};
```

Now combinations are trivial:

```cpp
auto raw       = std::make_unique<FileDataSource>();
auto encrypted = std::make_unique<EncryptionDecorator>(std::move(raw));
auto both      = std::make_unique<CompressionDecorator>(std::move(encrypted));

both->writeData("hello");
// prints: [file write] ENC(ZIP(hello))
```

You can stack any decorator in any order. **2^N combinations from N decorator classes**, no inheritance explosion.

## Class diagram

```mermaid
classDiagram
    class IDataSource {
        <<interface>>
        +writeData(s)
    }
    class FileDataSource {
        +writeData(s)
    }
    class DataSourceDecorator {
        -wrapped : IDataSource
        +writeData(s)
    }
    class EncryptionDecorator
    class CompressionDecorator

    IDataSource <|.. FileDataSource
    IDataSource <|.. DataSourceDecorator
    DataSourceDecorator <|-- EncryptionDecorator
    DataSourceDecorator <|-- CompressionDecorator
    DataSourceDecorator o--> IDataSource : wraps
```

## When to use Decorator

- You want to add behavior to objects without modifying them
- You need *combinations* of behaviors at runtime (logging + caching + retry, in this order)
- Subclassing every combination would explode your class count
- Behavior must be transparent to the client (same interface)

Common LLD uses:

- Logging wrapper for a service (log every request)
- Caching wrapper for a slow function
- Retry wrapper for a flaky network call
- Encryption / compression streams
- "Pizza with toppings" — the textbook decorator example

## When NOT to use Decorator

- You only want one fixed behavior — direct call works fine
- You need a *different* interface — that's Adapter
- You're adding many unrelated responsibilities — split into separate classes
- The added behavior wants to *control* access (lazy, auth, remote) — that's Proxy

## Pros and cons

Pros:

- Add/remove responsibilities at runtime
- Combinations don't explode class count
- Each decorator is one focused responsibility (SRP)
- Open/Closed: add a new decorator without touching existing classes

Cons:

- More small classes
- Stacking many decorators makes debugging harder ("why am I getting this output?")
- Order matters: `Encrypt(Compress(x))` ≠ `Compress(Encrypt(x))`. The client must know.
- Equality/identity gets messy: two wrapped objects look identical from outside but behave differently

## Pattern collisions

- **vs Proxy** — Both wrap an object. Decorator *adds* behavior; Proxy *controls* access (lazy, auth, remote, caching access).
- **vs Inheritance** — Decorator gives you runtime composition; inheritance is compile-time. With orthogonal options, decorator scales linearly; inheritance explodes.
- **vs Adapter** — Adapter changes interface; Decorator preserves interface.
- **vs Composite** — Composite is a *tree* of components. Decorator is a *chain* — exactly one wrapped child.
- **vs Chain of Responsibility** — Both chain wrappers. CoR can *stop* the chain (one handler handles, the rest are skipped). Decorator always delegates.

## Common interview follow-ups

- **"What if a decorator wants to short-circuit (e.g., a cache hit)?"** → That's actually fine — the cache decorator just doesn't call `wrapped->method()` on hit. Some say at that point it edges toward Proxy/CoR.
- **"How do you set decorator order?"** → The construction order *is* the order. Often hidden behind a Builder.
- **"How do you test a stack of decorators?"** → Each decorator unit-tested with a mock `IDataSource`. Integration tests verify the stack composes correctly.
- **"What about thread safety?"** → Each decorator is responsible for its own. Wrapping a non-thread-safe component in a thread-safe-decorator is a common design.

## Code

See [`decorator.cpp`](decorator.cpp) for a `IDataSource` with encryption + compression decorators, and a Pizza-with-toppings example.

## Practice

See [`practice.md`](practice.md).

---

Continue to [Facade →](../03_facade/README.md)
