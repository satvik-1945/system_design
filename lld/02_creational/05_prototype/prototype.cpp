// Prototype — shapes + registry of preconfigured shapes.
//
// Build:  g++ -std=c++17 -O2 -Wall prototype.cpp -o prototype && ./prototype

#include <iostream>
#include <map>
#include <memory>
#include <string>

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
    std::unique_ptr<Shape> clone() const override { return std::make_unique<Circle>(*this); }
    void draw() const override {
        std::cout << "circle @(" << x_ << "," << y_ << ") r=" << r_ << '\n';
    }
};

class Rectangle : public Shape {
    int x_, y_, w_, h_;
public:
    Rectangle(int x, int y, int w, int h) : x_(x), y_(y), w_(w), h_(h) {}
    std::unique_ptr<Shape> clone() const override { return std::make_unique<Rectangle>(*this); }
    void draw() const override {
        std::cout << "rect   @(" << x_ << "," << y_ << ") " << w_ << 'x' << h_ << '\n';
    }
};

class ShapeRegistry {
    std::map<std::string, std::unique_ptr<Shape>> protos_;
public:
    void registerProto(const std::string& key, std::unique_ptr<Shape> p) {
        protos_[key] = std::move(p);
    }
    std::unique_ptr<Shape> create(const std::string& key) const {
        return protos_.at(key)->clone();
    }
};

int main() {
    ShapeRegistry reg;
    reg.registerProto("smallCircle", std::make_unique<Circle>(0, 0, 5));
    reg.registerProto("logoBox",     std::make_unique<Rectangle>(10, 10, 200, 50));

    auto a = reg.create("smallCircle");
    auto b = reg.create("smallCircle");
    auto c = reg.create("logoBox");

    a->draw(); b->draw(); c->draw();

    // Prove they're distinct objects (not aliased).
    std::cout << "different addresses: " << std::boolalpha << (a.get() != b.get()) << '\n';
}
