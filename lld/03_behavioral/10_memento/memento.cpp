// Memento — text editor undo via state snapshots.
//
// Build:  g++ -std=c++17 -O2 -Wall memento.cpp -o memento && ./memento

#include <iostream>
#include <stack>
#include <string>

class TextEditor;

class EditorMemento {
    friend class TextEditor;
    std::string text_;
    explicit EditorMemento(std::string t) : text_(std::move(t)) {}
};

class TextEditor {
    std::string text_;
public:
    void type(const std::string& s) { text_ += s; }
    void clear()                     { text_.clear(); }
    const std::string& get() const   { return text_; }
    EditorMemento save() const       { return EditorMemento(text_); }
    void restore(const EditorMemento& m) { text_ = m.text_; }
};

class History {
    std::stack<EditorMemento> stack_;
public:
    void push(EditorMemento m) { stack_.push(std::move(m)); }
    EditorMemento pop()        { auto m = std::move(stack_.top()); stack_.pop(); return m; }
    bool empty() const         { return stack_.empty(); }
};

int main() {
    TextEditor ed;
    History    hist;

    auto step = [&](const std::string& s) {
        hist.push(ed.save());
        ed.type(s);
        std::cout << "  '" << ed.get() << "'\n";
    };

    step("hello ");
    step("world");
    step(", how are you?");

    std::cout << "-- undo twice --\n";
    ed.restore(hist.pop()); std::cout << "  '" << ed.get() << "'\n";
    ed.restore(hist.pop()); std::cout << "  '" << ed.get() << "'\n";
}
