# Composite

> Compose objects into tree structures to represent part-whole hierarchies. Composite lets clients treat individual objects and compositions of objects uniformly.

**Interview frequency:** Medium. Asked for file system, organization chart, GUI widget tree, expression trees.

---

## Intent

Some problems are naturally trees. A folder contains files *and* sub-folders. A panel contains widgets *and* sub-panels. The client wants to call `size()` or `render()` on either kind without caring which.

Composite lets a parent class present the same interface as its children, so client code uses one type — `Component` — for both leaves and branches.

## Real-world analogy

A folder. `size(folder)` is "sum of all files inside, recursively." Same method works on a single file (returns its own size).

## Class diagram

```mermaid
classDiagram
    class Component {
        <<interface>>
        +size() int
        +print(indent)
    }
    class File
    class Folder {
        -children : Component[]
        +add(c)
    }
    Component <|.. File
    Component <|.. Folder
    Folder o--> Component
```

## When to use

- Tree-shaped data with leaves and branches that share an interface
- Operations that recursively traverse the tree

## When NOT to use

- The "tree" is shallow / always exactly two levels — direct types are simpler
- Leaves and branches need very different interfaces — Composite forces a join interface that's awkward

## Pattern collisions

- **vs Decorator** — Both wrap a `Component`. Decorator has *exactly one* wrapped child and adds behavior. Composite has *many* children and aggregates.
- **vs Visitor** — Visitor traverses a Composite externally. Often paired.

## Code

See [`composite.cpp`](composite.cpp).
