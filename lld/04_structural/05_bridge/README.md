# Bridge

> Decouple an abstraction from its implementation so that the two can vary independently.

**Interview frequency:** Low-medium. Comes up with cross-platform UI, multi-format renderers, multi-DB drivers.

---

## Intent

You have two orthogonal axes of variation:

- abstraction (`Shape`: `Circle`, `Square`, `Triangle`)
- implementation (`Renderer`: `OpenGL`, `Vulkan`, `Software`)

If you make every combination a class, you get *N × M* classes. Bridge has each side stay independent: the abstraction *holds a pointer to* the implementation interface and delegates the platform-specific work.

## Class diagram

```mermaid
classDiagram
    class Shape {
        <<abstract>>
        -renderer : Renderer
        +draw()
    }
    class Circle
    class Square
    class Renderer {
        <<interface>>
        +renderCircle(r)
        +renderSquare(s)
    }
    class OpenGLRenderer
    class SoftwareRenderer

    Shape <|-- Circle
    Shape <|-- Square
    Renderer <|.. OpenGLRenderer
    Renderer <|.. SoftwareRenderer
    Shape o--> Renderer : bridges
```

## When to use

- Two orthogonal axes of variation
- You want runtime swap of implementation
- You want to add a new abstraction or implementation without editing the other side

## Pattern collisions

- **vs Adapter** — Adapter is *retrofit* for incompatible interfaces. Bridge is *upfront* design separating axes.
- **vs Strategy** — Bridge is whole-class structure. Strategy is one swappable algorithm step. They look similar at a glance.

## Code

See [`bridge.cpp`](bridge.cpp).
