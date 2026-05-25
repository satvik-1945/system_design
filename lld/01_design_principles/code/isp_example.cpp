// ISP — Interface Segregation Principle
//
// Build:  g++ -std=c++17 -O2 -Wall isp_example.cpp -o isp && ./isp
//
// Don't force a class to implement methods it doesn't need. Split a fat
// interface into role-shaped interfaces.

#include <iostream>

class Workable  { public: virtual ~Workable()  = default; virtual void work()  = 0; };
class Eatable   { public: virtual ~Eatable()   = default; virtual void eat()   = 0; };
class Sleepable { public: virtual ~Sleepable() = default; virtual void sleep() = 0; };

class HumanWorker : public Workable, public Eatable, public Sleepable {
public:
    void work()  override { std::cout << "Human writing code\n"; }
    void eat()   override { std::cout << "Human eating lunch\n"; }
    void sleep() override { std::cout << "Human sleeping\n"; }
};

class RobotWorker : public Workable {
public:
    void work() override { std::cout << "Robot welding part #42\n"; }
};

// Clients only depend on what they use.
void runShift(Workable& w) { w.work(); }
void lunchBreak(Eatable& e) { e.eat(); }

int main() {
    HumanWorker alice;
    RobotWorker r2d2;

    runShift(alice);
    runShift(r2d2);     // robots can work
    lunchBreak(alice);  // only humans can eat — types enforce it
    // lunchBreak(r2d2); // would not compile: RobotWorker isn't Eatable
}
