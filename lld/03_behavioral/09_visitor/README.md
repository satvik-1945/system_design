# Visitor

> Represent an operation to be performed on the elements of an object structure. Visitor lets you define a new operation without changing the classes of the elements on which it operates.

**Interview frequency:** Low. Asked when prompts mention many *operations* over a fixed *type hierarchy* (compiler IR, document object model, AST).

---

## Intent

You have a class hierarchy that's stable, but you need to add new *operations* over it (print, evaluate, type-check, optimize, render to HTML, render to PDF). Every new operation would touch every class. **Visitor** flips this: each operation is a `Visitor` class that knows how to handle each element type.

The trade-off:

- Adding a new **operation** is easy (one new visitor class).
- Adding a new **element type** is hard (every visitor needs a new method).

Choose Visitor when the type hierarchy is stable.

## Class diagram

```mermaid
classDiagram
    class Element {
        <<interface>>
        +accept(v : Visitor)
    }
    class Circle
    class Rectangle
    class Visitor {
        <<interface>>
        +visit(c : Circle)
        +visit(r : Rectangle)
    }
    class AreaVisitor
    class PerimeterVisitor

    Element <|.. Circle
    Element <|.. Rectangle
    Visitor <|.. AreaVisitor
    Visitor <|.. PerimeterVisitor
    Circle ..> Visitor
    Rectangle ..> Visitor
```

## Solution

```cpp
class Circle; class Rectangle;
class Visitor {
public:
    virtual ~Visitor() = default;
    virtual void visit(Circle&)    = 0;
    virtual void visit(Rectangle&) = 0;
};

class Element {
public:
    virtual ~Element() = default;
    virtual void accept(Visitor&) = 0;
};
class Circle : public Element {
public:
    double r;
    void accept(Visitor& v) override { v.visit(*this); }
};
class Rectangle : public Element {
public:
    double w, h;
    void accept(Visitor& v) override { v.visit(*this); }
};
```

## Pattern collisions

- **vs Strategy** — Strategy varies one algorithm. Visitor adds many new operations across many types.
- **vs Template Method** — Template Method customizes one operation. Visitor adds many.

## Common interview follow-ups

- **"How do you add a new element type?"** → Edit the `Visitor` interface and every visitor. This is Visitor's well-known cost; pick it knowing this.

## Code

See [`visitor.cpp`](visitor.cpp).
