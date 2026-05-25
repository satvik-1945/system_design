#pragma once
#include "cash_register.h"
#include "inventory.h"
#include "vm_state.h"
#include <memory>

class VendingMachine {
public:
    VendingMachine(Inventory inv, CashRegister reg);

    void insertCoin(int value)              { state_->insertCoin(*this, value); }
    void selectItem(const std::string& code){ state_->selectItem(*this, code); }
    void cancel()                           { state_->cancel(*this); }

    Inventory&    inventory() { return inv_; }
    CashRegister& cashRegister() { return reg_; }
    int&          credit() { return credit_; }

    void setState(std::unique_ptr<VMState> s);
    const char* stateName() const { return state_->name(); }

private:
    Inventory                  inv_;
    CashRegister               reg_;
    int                        credit_ = 0;
    std::unique_ptr<VMState>   state_;
};
