# Prototype

> Specify the kinds of objects to create using a prototypical instance, and create new objects by copying this prototype.

**Interview frequency:** Low. Asked when prompts mention expensive construction, simulations, or "duplicate this object."

---

## Intent

Sometimes constructing an object from scratch is expensive (loads from disk, computes a graph, calls a slow service). When you need many similar objects, build *one* and clone it. Prototype is the polymorphic clone interface.

## Real-world analogy

A document template. You don't write the company letterhead from scratch every time — you open the template and customize it. The template is the prototype.

## The principle

A class declares a `clone()` method. Subclasses override it to return a new instance with the same field values.

```cpp
class Shape {
public:
    virtual ~Shape() = default;
    virtual std::unique_ptr<Shape> clone() const = 0;
    virtual void draw() const = 0;
};

class Circle : public Shape {
    int x_, y_, r_;
public:
    Circle(int x, int y, int r) : x_(x), y_(y), r_(r) {}
    std::unique_ptr<Shape> clone() const override {
        return std::make_unique<Circle>(*this);   // copy constructor
    }
    void draw() const override {
        std::cout << "circle (" << x_ << "," << y_ << ") r=" << r_ << '\n';
    }
};
```

The caller can hold a `Shape*` and clone polymorphically without knowing the concrete type.

## Class diagram

```mermaid
classDiagram
    class Prototype {
        <<interface>>
        +clone() Prototype
    }
    class Circle
    class Rectangle
    Prototype <|.. Circle
    Prototype <|.. Rectangle
```

## When to use Prototype

- Construction is **expensive** (file I/O, network, heavy computation)
- You need **runtime polymorphic copying** without writing a `switch` on type
- You want a **registry of pre-configured prototypes** that callers clone (game enemy types, document templates)

## When NOT to use Prototype

- The objects are cheap to construct — just construct
- The class hierarchy doesn't need polymorphic copying (a copy constructor on the concrete type is enough)
- The object owns external resources you don't want shared (file handles, sockets) — clone semantics get muddy

## Deep vs shallow copy

The single biggest gotcha. If your object holds:

- value-typed members → default copy is fine (deep)
- raw pointers → default copy is shallow; cloned objects share the pointed-to memory; usually wrong
- `unique_ptr` → not copyable by default; you must implement `clone()` to deep-copy
- `shared_ptr` → reference-shared by default; might be intentional (flyweight) or not

Document and test what your `clone()` does.

## Pattern collisions

- **vs Factory** — Factory builds *fresh*. Prototype builds by *copying*.
- **vs Copy constructor** — Prototype is *polymorphic copy*. Copy constructor is concrete-type copy.
- **vs Memento** — Memento captures state to *restore later* on the same object. Prototype captures structure to *create another similar one*.

## Code

See [`prototype.cpp`](prototype.cpp) for shapes + a registry of pre-configured shapes (a "shape kit").
