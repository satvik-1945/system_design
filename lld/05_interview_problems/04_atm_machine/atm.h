#pragma once
#include "atm_state.h"
#include "bank.h"
#include "dispenser.h"
#include <memory>

class ATM {
public:
    ATM(BankService& bank, CashDispenser dispenser);

    // Public API — all delegate to the current state.
    void insertCard(const Card& c)                { state_->insertCard(*this, c); }
    void enterPin(const std::string& pin)         { state_->enterPin(*this, pin); }
    void selectWithdraw(int amount)               { state_->selectWithdraw(*this, amount); }
    void selectBalance()                          { state_->selectBalance(*this); }
    void cancel()                                 { state_->cancel(*this); }

    // Used by states (caller is the ATM itself):
    BankService&    bank()      { return bank_; }
    CashDispenser&  dispenser() { return dispenser_; }
    Card&           card()      { return currentCard_; }
    int&            pinAttempts(){ return pinAttempts_; }

    void setState(std::unique_ptr<ATMState> s);
    const char* stateName() const { return state_->name(); }

private:
    BankService&                   bank_;
    CashDispenser                  dispenser_;
    Card                           currentCard_;
    int                            pinAttempts_ = 0;
    std::unique_ptr<ATMState>      state_;
};
