// Visitor — area and perimeter operations on shapes.
//
// Build:  g++ -std=c++17 -O2 -Wall visitor.cpp -o visitor && ./visitor

#include <cmath>
#include <iostream>
#include <memory>
#include <vector>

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
    explicit Circle(double rr) : r(rr) {}
    void accept(Visitor& v) override { v.visit(*this); }
};
class Rectangle : public Element {
public:
    double w, h;
    Rectangle(double ww, double hh) : w(ww), h(hh) {}
    void accept(Visitor& v) override { v.visit(*this); }
};

class AreaVisitor : public Visitor {
public:
    double total = 0;
    void visit(Circle& c)    override { total += M_PI * c.r * c.r; }
    void visit(Rectangle& r) override { total += r.w * r.h; }
};
class PerimeterVisitor : public Visitor {
public:
    double total = 0;
    void visit(Circle& c)    override { total += 2 * M_PI * c.r; }
    void visit(Rectangle& r) override { total += 2 * (r.w + r.h); }
};

int main() {
    std::vector<std::unique_ptr<Element>> shapes;
    shapes.push_back(std::make_unique<Circle>(2.0));
    shapes.push_back(std::make_unique<Rectangle>(3.0, 4.0));
    shapes.push_back(std::make_unique<Circle>(1.0));

    AreaVisitor       a;
    PerimeterVisitor  p;
    for (auto& s : shapes) { s->accept(a); s->accept(p); }

    std::cout << "total area:      " << a.total << '\n';
    std::cout << "total perimeter: " << p.total << '\n';
}
