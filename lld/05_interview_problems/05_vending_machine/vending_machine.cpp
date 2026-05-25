#include "vending_machine.h"
#include <iostream>

VendingMachine::VendingMachine(Inventory inv, CashRegister reg)
    : inv_(std::move(inv)), reg_(std::move(reg)),
      state_(std::make_unique<IdleState>())
{
    if (inv_.allEmpty()) state_ = std::make_unique<OutOfStockState>();
}

void VendingMachine::setState(std::unique_ptr<VMState> s) {
    std::cout << "  [transition] " << state_->name() << " -> " << s->name() << '\n';
    state_ = std::move(s);
}
