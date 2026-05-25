# Memento

> Without violating encapsulation, capture and externalize an object's internal state so that the object can be restored to this state later.

**Interview frequency:** Low. Asked specifically when a prompt mentions undo, snapshot, or save/load.

---

## Intent

You want to take a snapshot of an object's state, hold onto it, and later restore the object exactly. But you don't want to expose all the object's private fields. Memento is the typed snapshot.

Three roles:

- **Originator** — the object whose state we save (`TextEditor`).
- **Memento** — the snapshot, opaque to outside callers (`EditorMemento`).
- **Caretaker** — holds mementos but doesn't peek inside (`History`).

## Solution

```cpp
class EditorMemento {
    friend class TextEditor;
    std::string text_;       // private to outsiders
    explicit EditorMemento(std::string t) : text_(std::move(t)) {}
};

class TextEditor {
    std::string text_;
public:
    void type(const std::string& s) { text_ += s; }
    EditorMemento save() const { return EditorMemento(text_); }
    void restore(const EditorMemento& m) { text_ = m.text_; }
    const std::string& get() const { return text_; }
};

class History {
    std::stack<EditorMemento> stack_;
public:
    void push(EditorMemento m) { stack_.push(std::move(m)); }
    EditorMemento pop()        { auto m = std::move(stack_.top()); stack_.pop(); return m; }
    bool empty() const         { return stack_.empty(); }
};
```

## Pattern collisions

- **vs Command (with undo)** — A command saves *what was done* (so it can invert). A memento saves *the entire state* (and restores blindly). Sometimes used together: command stores a memento.

## Code

See [`memento.cpp`](memento.cpp).
