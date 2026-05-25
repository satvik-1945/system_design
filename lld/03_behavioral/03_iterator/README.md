# Iterator

> Provide a way to access the elements of an aggregate object sequentially without exposing its underlying representation.

**Interview frequency:** Medium. Asked when prompts involve custom data structures (graph traversal, file system, paginated APIs).

---

## Intent

Sometimes a collection has internal structure you don't want callers to see — a tree, a linked list, a paginated remote list. **Iterator** is a tiny object that walks the collection without leaking the structure.

C++ already has the iterator concept built in (`begin()`, `end()`). For interviews, demonstrate fluency with both your own iterator interface (a la GoF) and the standard C++ idiom.

## Real-world analogy

A TV remote. You press "next channel" to advance. You don't care whether channels are stored in an array, a sorted set, or a list — the remote gives you "current" and "next" semantics.

## Solution

```cpp
template <typename T>
class Iterator {
public:
    virtual ~Iterator() = default;
    virtual bool hasNext() const = 0;
    virtual T    next() = 0;
};

template <typename T>
class RingBuffer {
    std::vector<T> data_;
    size_t head_ = 0, size_ = 0, cap_;
public:
    explicit RingBuffer(size_t cap) : data_(cap), cap_(cap) {}
    void push(T v) { /* ... */ }

    class Iter : public Iterator<T> {
        const RingBuffer& rb_; size_t i_ = 0;
    public:
        explicit Iter(const RingBuffer& rb) : rb_(rb) {}
        bool hasNext() const override { return i_ < rb_.size_; }
        T    next() override          { return rb_.data_[(rb_.head_ + i_++) % rb_.cap_]; }
    };

    std::unique_ptr<Iterator<T>> iterator() const {
        return std::make_unique<Iter>(*this);
    }
};
```

## When to use Iterator

- The collection is non-trivial (paginated, lazy, tree, graph)
- You want polymorphic traversal across different collection types
- You want lazy evaluation (don't load the next page until requested)
- You want multiple concurrent iterators

## Pattern collisions

- **vs Composite** — Iterator traverses; Composite is the *structure* being traversed.
- **vs Visitor** — Visitor adds operations across types; Iterator walks one type.
- **vs Generator (Python `yield`)** — Same idea; iterators are the OOP version.

## Code

See [`iterator.cpp`](iterator.cpp) for both a hand-rolled iterator and a STL-compatible iterator.
