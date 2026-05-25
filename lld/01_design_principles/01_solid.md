# SOLID

The five principles below were named by Robert C. Martin ("Uncle Bob"). They are not laws — they are the *defaults you reach for when nothing else tells you what to do*. Every design pattern in this course is, ultimately, a recipe for satisfying one or more of them.

```
S - Single Responsibility Principle
O - Open/Closed Principle
L - Liskov Substitution Principle
I - Interface Segregation Principle
D - Dependency Inversion Principle
```

You will be asked to recite SOLID by initial in roughly 1 in 3 LLD interviews. Memorize.

---

## S — Single Responsibility Principle (SRP)

> A class should have one, and only one, reason to change.

A "reason to change" is a stakeholder. If the marketing team can force a change to your class, *and* the database team can force a change to your class, *and* the auditing team can force a change to your class, that class has three responsibilities. It is fragile.

### Bad: a class that does invoicing, persistence, and notifications

```cpp
class Invoice {
public:
    void calculateTotal();
    void saveToDatabase();          // DB team owns this
    void printInvoice();            // formatting team owns this
    void sendEmail();               // notifications team owns this
};
```

A change in *any one* team's requirements ripples into `Invoice`. Worse, `Invoice` now needs to know about your DB driver, your printer driver, *and* your SMTP client. Compile times balloon. Tests need 3 mocks.

### Good: split by stakeholder

```cpp
class Invoice {                         // owned by billing
public:
    double calculateTotal() const;
};

class InvoiceRepository {               // owned by DB team
public:
    void save(const Invoice&);
};

class InvoicePrinter {                  // owned by formatting team
public:
    std::string format(const Invoice&) const;
};

class InvoiceNotifier {                 // owned by notifications team
public:
    void emailToCustomer(const Invoice&) const;
};
```

Now each class has exactly one reason to change. See [`code/srp_example.cpp`](code/srp_example.cpp) for a runnable version.

### How to spot SRP violations

- The class name has "and" in it (`UserAndAuth`, `OrderManagerAndPaymentProcessor`).
- The class has methods at wildly different abstraction levels (`computeTax()` next to `flushBuffer()`).
- The class has private helpers that operate on totally different fields than its public methods.
- You find yourself writing the comment `// --- persistence helpers below ---` to break it up.

---

## O — Open/Closed Principle (OCP)

> Software entities should be open for extension, but closed for modification.

You should be able to **add new behavior without editing existing code**. The standard mechanism is polymorphism: define an abstract base, then subclass it.

### Bad: an `if`-cascade that grows every time

```cpp
class DiscountCalculator {
public:
    double apply(const std::string& type, double amount) {
        if (type == "regular")        return amount;
        else if (type == "premium")   return amount * 0.9;
        else if (type == "vip")       return amount * 0.8;
        // every new tier means EDITING this method
        return amount;
    }
};
```

Every new customer tier requires editing `DiscountCalculator`. That class is **open for modification, closed for extension** — the exact opposite of what we want. Re-testing all old paths after every change. Merge conflicts when two engineers add tiers in parallel.

### Good: subclasses for each new variation

```cpp
class DiscountStrategy {
public:
    virtual ~DiscountStrategy() = default;
    virtual double apply(double amount) const = 0;
};

class RegularDiscount : public DiscountStrategy {
public:
    double apply(double amount) const override { return amount; }
};

class PremiumDiscount : public DiscountStrategy {
public:
    double apply(double amount) const override { return amount * 0.9; }
};

class VipDiscount : public DiscountStrategy {
public:
    double apply(double amount) const override { return amount * 0.8; }
};

// adding "PlatinumDiscount" means writing ONE new class.
// no existing class is touched.
```

This is also the **Strategy** pattern. OCP is the principle. Strategy is the recipe. See [`code/ocp_example.cpp`](code/ocp_example.cpp).

### When NOT to apply OCP

OCP has a cost: every variation point you build is a new abstraction. Build one for every `if` and your code becomes a maze. Apply OCP **where you have already seen change happen at least twice** (the rule of three). Premature OCP is just YAGNI in a wig.

---

## L — Liskov Substitution Principle (LSP)

> Objects of a subtype must be substitutable for objects of their supertype without altering the correctness of the program.

If client code is written against `Bird`, and you pass it a `Penguin`, the program must still behave correctly. If `Penguin::fly()` throws because penguins can't fly, you have *broken the substitution* — the client expected `fly()` to work for any `Bird`.

### Bad: the classic Square / Rectangle problem

```cpp
class Rectangle {
protected:
    int width_, height_;
public:
    virtual void setWidth(int w)  { width_ = w; }
    virtual void setHeight(int h) { height_ = h; }
    int area() const { return width_ * height_; }
};

class Square : public Rectangle {
public:
    // a square's width and height MUST be equal
    void setWidth(int w)  override { width_ = w; height_ = w; }
    void setHeight(int h) override { width_ = h; height_ = h; }
};

// now this innocent client code is WRONG for Square:
void test(Rectangle& r) {
    r.setWidth(5);
    r.setHeight(4);
    assert(r.area() == 20);   // FAILS for Square — area is 16
}
```

`Square` is a `Rectangle` mathematically but **not behaviorally**. A function that works for any `Rectangle` cannot rely on independent width/height — but most clients reasonably assume it can.

### Good: don't force the inheritance

```cpp
class Shape {
public:
    virtual ~Shape() = default;
    virtual int area() const = 0;
};

class Rectangle : public Shape {
    int width_, height_;
public:
    Rectangle(int w, int h) : width_(w), height_(h) {}
    int area() const override { return width_ * height_; }
};

class Square : public Shape {
    int side_;
public:
    explicit Square(int s) : side_(s) {}
    int area() const override { return side_ * side_; }
};
```

A `Square` is a `Shape`, but it is *not* a `Rectangle` for the purposes of substitution. Don't fight the type system to win a math argument. See [`code/lsp_example.cpp`](code/lsp_example.cpp).

### LSP smells

- A subclass overrides a method to throw `UnsupportedOperationException` (Java) or `assert(false)` (C++).
- A subclass weakens preconditions (accepts more) — that's fine.
- A subclass strengthens preconditions (accepts less) — **violates LSP**.
- A subclass weakens postconditions (returns less guaranteed) — **violates LSP**.

---

## I — Interface Segregation Principle (ISP)

> Clients should not be forced to depend on methods they do not use.

Many small interfaces beat one fat interface. ISP is SRP's twin, applied to *interfaces* instead of *classes*.

### Bad: one fat `Worker` interface

```cpp
class Worker {
public:
    virtual ~Worker() = default;
    virtual void work() = 0;
    virtual void eat() = 0;     // robots don't eat
    virtual void sleep() = 0;   // robots don't sleep
};

class HumanWorker : public Worker {
    void work()  override { /* ... */ }
    void eat()   override { /* ... */ }
    void sleep() override { /* ... */ }
};

class RobotWorker : public Worker {
    void work()  override { /* ... */ }
    void eat()   override { /* nothing meaningful */ }   // smell
    void sleep() override { /* nothing meaningful */ }   // smell
};
```

`RobotWorker` is forced to implement methods that don't apply. Worse, code that *only cares about work* now still depends on `eat()` and `sleep()` transitively.

### Good: split into role-shaped interfaces

```cpp
class Workable { public: virtual ~Workable() = default; virtual void work() = 0; };
class Eatable  { public: virtual ~Eatable()  = default; virtual void eat()  = 0; };
class Sleepable{ public: virtual ~Sleepable()= default; virtual void sleep()= 0; };

class HumanWorker : public Workable, public Eatable, public Sleepable {
    void work()  override { /* ... */ }
    void eat()   override { /* ... */ }
    void sleep() override { /* ... */ }
};

class RobotWorker : public Workable {
    void work()  override { /* ... */ }
};
```

A client that only needs to make things work can take a `Workable&`. It doesn't accidentally depend on eating. See [`code/isp_example.cpp`](code/isp_example.cpp).

### Practical rule

If two callers consume different subsets of an interface's methods, there are two interfaces hiding inside one.

---

## D — Dependency Inversion Principle (DIP)

> High-level modules should not depend on low-level modules. Both should depend on abstractions. Abstractions should not depend on details. Details should depend on abstractions.

In English: **classes should talk to interfaces, not to concrete classes**. Then you can swap implementations (real → mock for tests, MySQL → Postgres for prod) without rewriting the caller.

### Bad: a high-level class hardcoded to a low-level one

```cpp
class MySQLDatabase {
public:
    void save(const std::string& data) { /* ... write to MySQL ... */ }
};

class OrderService {
    MySQLDatabase db_;                              // hardcoded dependency
public:
    void placeOrder(const std::string& data) {
        db_.save(data);
    }
};
```

`OrderService` cannot be unit-tested without spinning up MySQL. Want to switch to Postgres? Edit `OrderService`. Want to add an audit log? Edit `OrderService`. The high-level business logic *depends* on the low-level storage detail.

### Good: depend on an abstraction, inject the concrete

```cpp
class Database {            // abstraction owned by the high-level layer
public:
    virtual ~Database() = default;
    virtual void save(const std::string& data) = 0;
};

class MySQLDatabase : public Database {
    void save(const std::string& data) override { /* ... */ }
};

class PostgresDatabase : public Database {
    void save(const std::string& data) override { /* ... */ }
};

class OrderService {
    Database& db_;                                    // depends on abstraction
public:
    explicit OrderService(Database& db) : db_(db) {}
    void placeOrder(const std::string& data) { db_.save(data); }
};
```

Now `OrderService` is testable with a `MockDatabase`, swappable to Postgres without changes, and can be reused with a `LoggingDatabase` decorator (see Decorator pattern). See [`code/dip_example.cpp`](code/dip_example.cpp).

### The "inversion" word

The name is confusing. Without DIP, the natural arrow is **high-level → low-level** ("`OrderService` uses `MySQLDatabase`"). With DIP, the arrow flips: the abstraction is owned by the *high-level* layer, and the *low-level* class implements it. Hence "inversion." DIP is the foundation of the **plugin** model in software architecture.

---

## How SOLID composes

In a well-designed system, you usually see SOLID applied together, not in isolation:

```mermaid
flowchart LR
    SRP[SRP: small classes] --> OCP[OCP: easy to add subclasses]
    OCP --> LSP[LSP: substitutable subclasses]
    LSP --> DIP[DIP: depend on abstractions]
    ISP[ISP: small interfaces] --> DIP
```

The Strategy pattern, for example, satisfies all five at once: a small strategy class (SRP), pluggable variants (OCP), drop-in substitutability (LSP), narrow `Strategy` interface (ISP), client depends on the abstraction (DIP).

---

## Interview-grade soundbites

You should be able to drop these into a sentence in an interview:

- **"This violates SRP — `Order` would change for billing reasons *and* for persistence reasons. I'll split persistence into a repository."**
- **"I want this to be open for extension, so I'll use a Strategy here — that's OCP."**
- **"`Square` shouldn't extend `Rectangle` — it would break LSP."**
- **"This interface is too fat. I'll split it by role per ISP."**
- **"`OrderService` shouldn't depend on `MySQLDatabase` directly — I'll inject a `Database` interface, that's DIP."**

---

## Practice

Try the [SRP exercise in `code/srp_example.cpp`](code/srp_example.cpp): refactor a `God` class into 3 smaller classes. The other principles each have their own runnable example.

Continue to [DRY →](02_dry.md)
