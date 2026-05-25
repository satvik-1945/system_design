// LSP — Liskov Substitution Principle
//
// Build:  g++ -std=c++17 -O2 -Wall lsp_example.cpp -o lsp && ./lsp
//
// We show the classic Square / Rectangle trap, then the LSP-clean version.

#include <cassert>
#include <iostream>
#include <memory>
#include <vector>

// ---- Bad: Square inherits from Rectangle, breaks substitutability ----
namespace bad {

class Rectangle {
protected:
    int w_ = 0, h_ = 0;
public:
    virtual ~Rectangle() = default;
    virtual void setWidth(int w)  { w_ = w; }
    virtual void setHeight(int h) { h_ = h; }
    int area() const { return w_ * h_; }
};

class Square : public Rectangle {
public:
    void setWidth(int w)  override { w_ = w; h_ = w; }
    void setHeight(int h) override { w_ = h; h_ = h; }
};

// Innocent client code: works for Rectangle, fails for Square.
bool clientExpectation(Rectangle& r) {
    r.setWidth(5);
    r.setHeight(4);
    return r.area() == 20;
}

} // namespace bad

// ---- Good: a Shape abstraction; Square and Rectangle are siblings ----
namespace good {

class Shape {
public:
    virtual ~Shape() = default;
    virtual int area() const = 0;
    virtual const char* name() const = 0;
};

class Rectangle : public Shape {
    int w_, h_;
public:
    Rectangle(int w, int h) : w_(w), h_(h) {}
    int area() const override { return w_ * h_; }
    const char* name() const override { return "Rectangle"; }
};

class Square : public Shape {
    int s_;
public:
    explicit Square(int s) : s_(s) {}
    int area() const override { return s_ * s_; }
    const char* name() const override { return "Square"; }
};

void printArea(const Shape& s) {
    std::cout << s.name() << " area=" << s.area() << '\n';
}

} // namespace good

int main() {
    // demonstrate the LSP violation
    bad::Rectangle r;
    bad::Square    s;
    std::cout << "bad::Rectangle works as expected? "
              << std::boolalpha << bad::clientExpectation(r) << '\n';
    std::cout << "bad::Square works as expected?    "
              << std::boolalpha << bad::clientExpectation(s) << '\n';

    // good design: just call the abstraction
    std::vector<std::unique_ptr<good::Shape>> shapes;
    shapes.emplace_back(std::make_unique<good::Rectangle>(5, 4));
    shapes.emplace_back(std::make_unique<good::Square>(5));
    for (const auto& sh : shapes) good::printArea(*sh);
}
