# Singleton

> Ensure a class has only one instance, and provide a global point of access to it. — Gang of Four

**Interview frequency:** Extreme. Asked by name in ~90% of LLD rounds.

---

## Intent

Sometimes there really is only one of something:

- one logger
- one configuration object
- one connection pool
- one parking-lot manager
- one database driver instance

Singleton makes that *physical* truth a *typed* truth — the type system itself prevents you from accidentally creating two.

## Real-world analogy

The CEO of a company. There can be *attempts* to create a second CEO (an interim, a parallel one), but the system rejects them. Anywhere in the company, "the CEO" refers to one specific person.

## The problem (without Singleton)

```cpp
class Logger {
public:
    void log(const std::string& msg) { /* writes to file */ }
};

// somewhere
Logger l1;
l1.log("user logged in");

// somewhere else, by a different engineer
Logger l2;
l2.log("user paid");
```

Two `Logger`s are now writing to the same file with no synchronization. Lines interleave. Or one logger holds the file open and the other can't write at all. The duplication is invisible until production breaks.

## Class diagram

```mermaid
classDiagram
    class Singleton {
        -static Singleton* instance
        -Singleton()
        +Singleton(const Singleton&)$ delete
        +operator=(const Singleton&)$ delete
        +static getInstance()$ Singleton&
        +businessLogic() void
    }
```

The constructor is private. The copy constructor and assignment operator are deleted. The only way to obtain an instance is `getInstance()`.

---

## Five C++ implementations (and which to use)

C++ has a small zoo of singleton implementations because each one balances thread-safety, lazy initialization, and lifetime guarantees differently. **Use the Meyers' singleton (#3) by default. Bring up the others only if asked.**

### 1. Naive (broken)

```cpp
class Logger {
    static Logger* instance_;
    Logger() = default;
public:
    static Logger* getInstance() {
        if (!instance_) instance_ = new Logger();
        return instance_;
    }
};
Logger* Logger::instance_ = nullptr;
```

Broken in any threaded program: two threads can both pass the `if (!instance_)` check and both call `new Logger()`. **Don't ship this.**

### 2. Mutex-locked (works, but slow)

```cpp
class Logger {
    static Logger*    instance_;
    static std::mutex mtx_;
    Logger() = default;
public:
    static Logger* getInstance() {
        std::lock_guard<std::mutex> lock(mtx_);
        if (!instance_) instance_ = new Logger();
        return instance_;
    }
};
```

Correct, but takes the mutex on *every* `getInstance()` call. Hot-path `Logger::getInstance()` becomes a contention point.

### 3. Meyers' singleton (the one you should use)

```cpp
class Logger {
    Logger() = default;
public:
    Logger(const Logger&)            = delete;
    Logger& operator=(const Logger&) = delete;

    static Logger& getInstance() {
        static Logger instance;     // C++11 guarantees this is thread-safe
        return instance;
    }

    void log(const std::string& msg) { /* ... */ }
};
```

Since C++11, the standard mandates that local-`static` initialization is thread-safe and runs exactly once. This is:

- Lazy (initialized on first call)
- Thread-safe (by language guarantee, no mutex in user code)
- No `new`, no leak, destroyed at program exit
- 8 lines of code

This is the answer the interviewer wants. Be ready to *say the words "Meyers' singleton"* and *cite C++11's static-init guarantee*.

### 4. `std::call_once` (works, more verbose)

```cpp
class Logger {
    static std::once_flag                   onceFlag_;
    static std::unique_ptr<Logger>          instance_;
    Logger() = default;
public:
    static Logger& getInstance() {
        std::call_once(onceFlag_, [] {
            instance_.reset(new Logger());
        });
        return *instance_;
    }
};
std::once_flag              Logger::onceFlag_;
std::unique_ptr<Logger>     Logger::instance_;
```

Equivalent to Meyers' but more code. Useful if you need to defer construction to a specific moment (post-config-load).

### 5. Eager singleton (rarely the right call)

```cpp
class Logger {
    Logger() = default;
public:
    static Logger& getInstance() {
        static Logger instance;
        return instance;
    }
};

// constructed at program start, even if never used
Logger& g_logger = Logger::getInstance();
```

Forces the singleton to exist before `main()` runs. Use only if you need that explicit ordering.

---

## When to use Singleton

- A logger or metrics aggregator
- A configuration object loaded from a file
- A connection pool / thread pool
- A registry of services / handlers
- The orchestrator class in a system that genuinely has only one (a `ParkingLot`, an `ATM`)

## When NOT to use Singleton

- **Anything that you might want to mock in tests.** Singletons are notoriously hard to test because they leak state across tests.
- **Anything that has logical reasons to exist multiply.** Two databases, two caches.
- **Anywhere "I just want a global"** — globals are the *anti-pattern*. Singleton dressed up as one is no better.

The biggest abuse of Singleton is: **it becomes a hidden global** that classes secretly reach for in their constructors. This is hostile to testing and to readers. If you find yourself calling `Foo::getInstance()` from inside another class's constructor, **pass `Foo&` as a constructor argument instead** (Dependency Injection).

## Pros and cons

Pros:

- Guarantees one instance exists
- Lazy initialization (Meyers' / mutex variants)
- Globally accessible by design

Cons:

- Hides dependencies (caller doesn't see them in the signature)
- Hard to mock for unit tests
- Couples code to the singleton's lifetime
- Multi-threaded global state is an error magnet
- Order-of-destruction issues across translation units

In modern code, **Singleton + Dependency Injection** is often a better pair: there's one instance, but it's *passed in* rather than reached for.

## Pattern collisions

- **vs Static class** — A class with all-static methods and no state is *not* a singleton. Singleton has state and identity.
- **vs Monostate** — Monostate (every instance shares static state) is a less common alternative when you want singleton-like state but normal-looking object syntax.
- **vs DI-managed bean** — In frameworks (Spring, Boost.DI), the framework guarantees one instance; you don't write the singleton yourself.

## Common interview follow-ups

- **"Now make it thread-safe."** → Meyers' singleton, cite C++11 §6.7.4.
- **"Why is the copy constructor deleted?"** → otherwise `Logger l = Logger::getInstance();` would create a second copy.
- **"How do you destroy the instance early / reset for tests?"** → you generally can't with Meyers'. Either use `std::call_once` + a `reset()` method (with appropriate locking), or restructure to DI.
- **"What about double-checked locking?"** → DCL was famously broken in pre-C++11; with C++11's memory model and `std::atomic`, you can write a correct DCL — but Meyers' is shorter and faster.
- **"What if my Logger needs to read a config file at construction time?"** → still fine. The Meyers' static is constructed at first call, by which time `main()` has loaded config.

## Code

See [`singleton.cpp`](singleton.cpp) for runnable versions of the naive, mutex, and Meyers' singletons side by side, with timing comparisons.

## Practice

See [`practice.md`](practice.md).

---

Continue to [Factory Method →](../02_factory/README.md)
