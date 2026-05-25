// State — turnstile + simple vending machine.
//
// Build:  g++ -std=c++17 -O2 -Wall state.cpp -o state && ./state

#include <iostream>
#include <memory>
#include <string>

// ====================================================================
// 1. Turnstile (Locked, Unlocked)
// ====================================================================
class Turnstile;

class TState {
public:
    virtual ~TState() = default;
    virtual void insertCoin(Turnstile& t) = 0;
    virtual void push(Turnstile& t)       = 0;
    virtual const char* name() const      = 0;
};

class Turnstile {
    std::unique_ptr<TState> state_;
public:
    Turnstile();
    void setState(std::unique_ptr<TState> s) {
        std::cout << "  [transition] " << state_->name()
                  << " -> " << s->name() << '\n';
        state_ = std::move(s);
    }
    void insertCoin() { state_->insertCoin(*this); }
    void push()       { state_->push(*this); }
    const char* state() const { return state_->name(); }
};

class LockedState : public TState {
public:
    void insertCoin(Turnstile& t) override;
    void push(Turnstile&) override {
        std::cout << "[ALARM] gate is locked\n";
    }
    const char* name() const override { return "Locked"; }
};

class UnlockedState : public TState {
public:
    void insertCoin(Turnstile&) override {
        std::cout << "coin refunded (already unlocked)\n";
    }
    void push(Turnstile& t) override;
    const char* name() const override { return "Unlocked"; }
};

Turnstile::Turnstile() : state_(std::make_unique<LockedState>()) {}

void LockedState::insertCoin(Turnstile& t) {
    std::cout << "click — unlocked\n";
    t.setState(std::make_unique<UnlockedState>());
}
void UnlockedState::push(Turnstile& t) {
    std::cout << "*pass through*\n";
    t.setState(std::make_unique<LockedState>());
}

// ====================================================================
// 2. Vending Machine (Idle, HasMoney, Dispensing, OutOfStock)
// ====================================================================
class VendingMachine;

class VState {
public:
    virtual ~VState() = default;
    virtual void insertMoney(VendingMachine& m, int cents) = 0;
    virtual void selectItem(VendingMachine& m, const std::string& code) = 0;
    virtual const char* name() const = 0;
};

class VendingMachine {
    std::unique_ptr<VState> state_;
    int                     credit_     = 0;
    int                     stock_      = 3;       // single-SKU for brevity
    int                     priceCents_ = 100;
public:
    VendingMachine();
    void setState(std::unique_ptr<VState> s) {
        std::cout << "  [transition] " << state_->name()
                  << " -> " << s->name() << '\n';
        state_ = std::move(s);
    }
    void insertMoney(int cents) { state_->insertMoney(*this, cents); }
    void selectItem(const std::string& code) { state_->selectItem(*this, code); }

    int  credit()    const { return credit_; }
    int  stock()     const { return stock_; }
    int  price()     const { return priceCents_; }
    void addCredit(int c)  { credit_ += c; }
    void resetCredit()     { credit_  = 0; }
    void decrementStock()  { --stock_; }
};

class IdleState     : public VState { public: void insertMoney(VendingMachine& m, int cents) override; void selectItem(VendingMachine&, const std::string&) override { std::cout << "insert money first\n"; } const char* name() const override { return "Idle"; } };
class HasMoneyState : public VState { public: void insertMoney(VendingMachine& m, int cents) override { m.addCredit(cents); std::cout << "credit now " << m.credit() << "c\n"; } void selectItem(VendingMachine& m, const std::string& code) override; const char* name() const override { return "HasMoney"; } };
class OutOfStockState: public VState{ public: void insertMoney(VendingMachine&, int) override { std::cout << "out of stock — refunding\n"; } void selectItem(VendingMachine&, const std::string&) override { std::cout << "out of stock\n"; } const char* name() const override { return "OutOfStock"; } };

VendingMachine::VendingMachine() : state_(std::make_unique<IdleState>()) {}

void IdleState::insertMoney(VendingMachine& m, int cents) {
    m.addCredit(cents);
    std::cout << "credit now " << m.credit() << "c\n";
    m.setState(std::make_unique<HasMoneyState>());
}
void HasMoneyState::selectItem(VendingMachine& m, const std::string& code) {
    if (m.credit() < m.price()) {
        std::cout << "need " << (m.price() - m.credit()) << "c more\n";
        return;
    }
    if (m.stock() <= 0) {
        std::cout << "OOS\n";
        m.setState(std::make_unique<OutOfStockState>());
        return;
    }
    std::cout << "dispensing item " << code << '\n';
    m.decrementStock();
    int change = m.credit() - m.price();
    if (change > 0) std::cout << "change: " << change << "c\n";
    m.resetCredit();
    if (m.stock() == 0) m.setState(std::make_unique<OutOfStockState>());
    else                m.setState(std::make_unique<IdleState>());
}

int main() {
    std::cout << "-- Turnstile --\n";
    Turnstile t;
    t.push();          // alarm
    t.insertCoin();    // unlock
    t.insertCoin();    // already unlocked
    t.push();          // pass

    std::cout << "\n-- Vending Machine --\n";
    VendingMachine vm;
    vm.selectItem("A1");        // refused: insert money first
    vm.insertMoney(50);          // -> HasMoney, credit 50
    vm.selectItem("A1");        // need 50 more
    vm.insertMoney(75);          // credit 125
    vm.selectItem("A1");        // dispense, change 25
    vm.insertMoney(100);
    vm.selectItem("A1");
    vm.insertMoney(100);
    vm.selectItem("A1");        // -> OutOfStock
    vm.insertMoney(100);        // refunded
}
