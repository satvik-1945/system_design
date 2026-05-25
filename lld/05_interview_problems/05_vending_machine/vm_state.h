#pragma once
#include <string>

class VendingMachine;

class VMState {
public:
    virtual ~VMState() = default;
    virtual void insertCoin(VendingMachine& vm, int value) = 0;
    virtual void selectItem(VendingMachine& vm, const std::string& code) = 0;
    virtual void cancel(VendingMachine& vm) = 0;
    virtual const char* name() const = 0;
};

class IdleState        : public VMState { public:
    void insertCoin(VendingMachine& vm, int value) override;
    void selectItem(VendingMachine&, const std::string&) override;
    void cancel(VendingMachine&) override;
    const char* name() const override { return "Idle"; }
};

class HasMoneyState    : public VMState { public:
    void insertCoin(VendingMachine& vm, int value) override;
    void selectItem(VendingMachine& vm, const std::string& code) override;
    void cancel(VendingMachine& vm) override;
    const char* name() const override { return "HasMoney"; }
};

class OutOfStockState  : public VMState { public:
    void insertCoin(VendingMachine& vm, int value) override;
    void selectItem(VendingMachine&, const std::string&) override;
    void cancel(VendingMachine& vm) override;
    const char* name() const override { return "OutOfStock"; }
};
