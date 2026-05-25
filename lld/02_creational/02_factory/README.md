# Factory Method

> Define an interface for creating an object, but let subclasses decide which class to instantiate.

**Interview frequency:** Very high. ~70% of LLD problems use a factory at some point.

---

## Intent

When you have a family of related classes and the *decision of which one to construct* depends on runtime input — a string, an enum, a config — Factory Method centralizes that decision in one place.

Without it, you find `if (type == "email") return new EmailNotifier;` scattered across the codebase. Every new notifier means editing every site.

## Real-world analogy

A pizza shop. You walk up and say "Margherita, please." The shop has one method `orderPizza(name)` that figures out the recipe internally and hands you a pizza. You never see the kitchen.

## The problem (without Factory)

```cpp
class Notification { public: virtual void send() = 0; virtual ~Notification() = default; };
class EmailNotification : public Notification { public: void send() override; };
class SmsNotification   : public Notification { public: void send() override; };
class PushNotification  : public Notification { public: void send() override; };

// Caller knows about every concrete class:
void notifyUser(const std::string& channel) {
    Notification* n = nullptr;
    if      (channel == "email") n = new EmailNotification();
    else if (channel == "sms")   n = new SmsNotification();
    else if (channel == "push")  n = new PushNotification();
    n->send();
    delete n;
}
```

Every caller must know all three classes. Add WhatsApp tomorrow → edit every caller. Violates **OCP**.

## The solution

Move the `if` into one place: a factory.

```cpp
class NotificationFactory {
public:
    static std::unique_ptr<Notification> create(const std::string& channel) {
        if (channel == "email") return std::make_unique<EmailNotification>();
        if (channel == "sms")   return std::make_unique<SmsNotification>();
        if (channel == "push")  return std::make_unique<PushNotification>();
        throw std::invalid_argument("unknown channel: " + channel);
    }
};

// Caller is now ignorant of concretes:
void notifyUser(const std::string& channel) {
    auto n = NotificationFactory::create(channel);
    n->send();
}
```

When WhatsApp arrives, you edit *one* place: the factory.

## Class diagram

```mermaid
classDiagram
    class Notification {
        <<interface>>
        +send() void
    }
    class EmailNotification {
        +send() void
    }
    class SmsNotification {
        +send() void
    }
    class PushNotification {
        +send() void
    }
    class NotificationFactory {
        +create(channel) Notification
    }

    Notification <|.. EmailNotification
    Notification <|.. SmsNotification
    Notification <|.. PushNotification
    NotificationFactory ..> Notification : creates
```

## Variants of the Factory

There are three flavors you should be able to recognize and name:

### 1. Simple Factory (technically not a GoF pattern)

A static method that takes a parameter and returns a base type. The version above. Most pragmatic for interviews. Easy to explain. Don't get hung up on whether the GoF "officially" considers this a factory — interviewers don't care.

### 2. Factory Method (the original GoF version)

A virtual method on a base class that subclasses override to decide which concrete to build. Used when the *creating class* itself is part of an inheritance hierarchy.

```cpp
class NotificationDispatcher {
public:
    virtual ~NotificationDispatcher() = default;
    void dispatch() {
        auto n = createNotification();   // factory method
        n->send();
    }
protected:
    virtual std::unique_ptr<Notification> createNotification() = 0;
};

class EmailDispatcher : public NotificationDispatcher {
protected:
    std::unique_ptr<Notification> createNotification() override {
        return std::make_unique<EmailNotification>();
    }
};
```

### 3. Registered Factory (the open-extension version)

The factory keeps a `map<string, function<unique_ptr<Notification>()>>`. New types register themselves at startup. Truly open for extension — adding a type doesn't even edit the factory.

```cpp
class NotificationFactory {
    std::map<std::string, std::function<std::unique_ptr<Notification>()>> creators_;
public:
    void registerType(const std::string& key,
                      std::function<std::unique_ptr<Notification>()> creator) {
        creators_[key] = std::move(creator);
    }
    std::unique_ptr<Notification> create(const std::string& key) {
        return creators_.at(key)();
    }
};
```

This is the version you cite when an interviewer asks "**how do you make this open for extension?**"

## When to use Factory

- Caller needs a base type but the concrete depends on runtime data
- You want a single place to change instantiation logic (logging, dependency injection, caching)
- You want to centralize complex construction (default values, validation, dependency wiring)
- You want to hide concrete classes behind an interface (DIP)

## When NOT to use Factory

- There's only one concrete class and there will plausibly only ever be one — direct construction is simpler (KISS).
- The construction logic is trivial and used in one place — wrap it in a function, not a class.

## Pros and cons

Pros:

- Decouples client code from concrete classes (DIP)
- One place to change instantiation logic
- Naming the construction (`create`) is more readable than overloaded constructors
- Enables polymorphism through a uniform interface

Cons:

- One more class / level of indirection
- Discovery (which factory creates X?) takes a moment longer
- Registered-factory variant adds startup-time boilerplate

## Pattern collisions

- **vs Abstract Factory** — Factory Method creates *one* product. Abstract Factory creates a *family* (Button + Checkbox + Menu, all in matching style).
- **vs Builder** — Factory creates an object in one call. Builder creates step-by-step. If you have 10 optional fields → Builder. If you have 1 required type discriminator → Factory.
- **vs Strategy** — Factory creates objects. Strategy *uses* objects. Often paired: a factory creates the right strategy.
- **vs Prototype** — Prototype clones an existing object. Factory builds from scratch.

## Common interview follow-ups

- **"How would you make this open to new types without editing the factory?"** → Registered factory variant.
- **"How is this different from Abstract Factory?"** → Factory creates one product; Abstract Factory creates a family of products that must be consistent.
- **"What if construction is expensive?"** → Cache instances, or use Prototype.
- **"What if the factory needs configuration?"** → make it an instance, not a static method, and inject the config.

## Code

See [`factory.cpp`](factory.cpp) for all three variants — Simple Factory, Factory Method, and Registered Factory — runnable side by side.

## Practice

See [`practice.md`](practice.md).

---

Continue to [Builder →](../04_builder/README.md)
