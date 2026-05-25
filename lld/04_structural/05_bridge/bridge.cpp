// Bridge — Shape × Renderer.
//
// Build:  g++ -std=c++17 -O2 -Wall bridge.cpp -o bridge && ./bridge

#include <iostream>
#include <memory>

class Renderer {
public:
    virtual ~Renderer() = default;
    virtual void renderCircle(double r) = 0;
    virtual void renderSquare(double s) = 0;
};

class OpenGLRenderer : public Renderer {
public:
    void renderCircle(double r) override { std::cout << "[OpenGL] circle r=" << r << '\n'; }
    void renderSquare(double s) override { std::cout << "[OpenGL] square s=" << s << '\n'; }
};
class SoftwareRenderer : public Renderer {
public:
    void renderCircle(double r) override { std::cout << "[SW] circle r=" << r << '\n'; }
    void renderSquare(double s) override { std::cout << "[SW] square s=" << s << '\n'; }
};

class Shape {
protected:
    Renderer& renderer_;
    explicit Shape(Renderer& r) : renderer_(r) {}
public:
    virtual ~Shape() = default;
    virtual void draw() = 0;
};

class Circle : public Shape {
    double r_;
public:
    Circle(Renderer& r, double radius) : Shape(r), r_(radius) {}
    void draw() override { renderer_.renderCircle(r_); }
};
class Square : public Shape {
    double s_;
public:
    Square(Renderer& r, double side) : Shape(r), s_(side) {}
    void draw() override { renderer_.renderSquare(s_); }
};

int main() {
    OpenGLRenderer  gl;
    SoftwareRenderer sw;

    Circle  cGl(gl, 3.0);
    Circle  cSw(sw, 3.0);
    Square  sGl(gl, 5.0);

    cGl.draw();
    cSw.draw();
    sGl.draw();
}
