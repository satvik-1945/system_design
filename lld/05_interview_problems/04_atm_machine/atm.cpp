#include "atm.h"
#include <iostream>

ATM::ATM(BankService& bank, CashDispenser dispenser)
    : bank_(bank), dispenser_(std::move(dispenser)),
      state_(std::make_unique<IdleState>()) {}

void ATM::setState(std::unique_ptr<ATMState> s) {
    std::cout << "  [transition] " << state_->name() << " -> " << s->name() << '\n';
    state_ = std::move(s);
}
