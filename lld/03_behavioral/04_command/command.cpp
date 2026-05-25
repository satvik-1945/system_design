// Command — remote control with undo and a macro.
//
// Build:  g++ -std=c++17 -O2 -Wall command.cpp -o command && ./command

#include <iostream>
#include <memory>
#include <stack>
#include <vector>

class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual void undo()    = 0;
};

// ---------- Receivers ----------
class Light {
    bool on_ = false;
public:
    void turnOn()  { on_ = true;  std::cout << "[Light] ON\n"; }
    void turnOff() { on_ = false; std::cout << "[Light] OFF\n"; }
};

class Stereo {
    int volume_ = 0;
public:
    void turnOn()           { std::cout << "[Stereo] ON\n"; }
    void turnOff()          { std::cout << "[Stereo] OFF\n"; }
    void setVolume(int v)   { volume_ = v; std::cout << "[Stereo] volume=" << volume_ << '\n'; }
    int  volume() const     { return volume_; }
};

// ---------- Concrete commands ----------
class LightOnCommand : public Command {
    Light& l_;
public:
    explicit LightOnCommand(Light& l) : l_(l) {}
    void execute() override { l_.turnOn();  }
    void undo()    override { l_.turnOff(); }
};

class StereoOnCommand : public Command {
    Stereo& s_;
public:
    explicit StereoOnCommand(Stereo& s) : s_(s) {}
    void execute() override { s_.turnOn();  s_.setVolume(11); }
    void undo()    override { s_.setVolume(0); s_.turnOff(); }
};

// Macro: a Composite of commands, with reverse-order undo.
class MacroCommand : public Command {
    std::vector<Command*> cmds_;
public:
    void add(Command* c) { cmds_.push_back(c); }
    void execute() override { for (auto* c : cmds_) c->execute(); }
    void undo()    override {
        for (auto it = cmds_.rbegin(); it != cmds_.rend(); ++it) (*it)->undo();
    }
};

// ---------- Invoker ----------
class RemoteControl {
    std::stack<Command*> history_;
public:
    void press(Command* c) {
        c->execute();
        history_.push(c);
    }
    void undoLast() {
        if (history_.empty()) {
            std::cout << "(nothing to undo)\n";
            return;
        }
        history_.top()->undo();
        history_.pop();
    }
};

int main() {
    Light  light;
    Stereo stereo;

    LightOnCommand  c1(light);
    StereoOnCommand c2(stereo);

    RemoteControl rc;
    rc.press(&c1);
    rc.press(&c2);
    std::cout << "-- undo --\n";
    rc.undoLast();
    rc.undoLast();
    rc.undoLast();   // empty

    std::cout << "\n-- macro: party mode --\n";
    MacroCommand party;
    party.add(&c1);
    party.add(&c2);
    rc.press(&party);
    std::cout << "-- undo macro --\n";
    rc.undoLast();
}
