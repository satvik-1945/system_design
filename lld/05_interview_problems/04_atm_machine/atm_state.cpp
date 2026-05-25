#include "atm_state.h"
#include "atm.h"
#include <iostream>
#include <memory>

// ------------- Idle -------------
void IdleState::insertCard(ATM& atm, const Card& c) {
    atm.card() = c;
    atm.pinAttempts() = 0;
    std::cout << "  card inserted: " << c.holder << '\n';
    atm.setState(std::make_unique<HasCardState>());
}
void IdleState::enterPin(ATM&, const std::string&)         { std::cout << "  insert card first\n"; }
void IdleState::selectWithdraw(ATM&, int)                  { std::cout << "  insert card first\n"; }
void IdleState::selectBalance(ATM&)                        { std::cout << "  insert card first\n"; }
void IdleState::cancel(ATM&)                               { std::cout << "  no operation in progress\n"; }

// ------------- HasCard -------------
void HasCardState::insertCard(ATM&, const Card&)           { std::cout << "  card already inserted\n"; }
void HasCardState::enterPin(ATM& atm, const std::string& pin) {
    if (atm.bank().verifyPin(atm.card(), pin)) {
        std::cout << "  pin OK\n";
        atm.setState(std::make_unique<AuthenticatedState>());
    } else {
        atm.pinAttempts()++;
        std::cout << "  bad pin (" << atm.pinAttempts() << "/3)\n";
        if (atm.pinAttempts() >= 3) {
            std::cout << "  card retained / ejected\n";
            atm.setState(std::make_unique<IdleState>());
        }
    }
}
void HasCardState::selectWithdraw(ATM&, int) { std::cout << "  enter pin first\n"; }
void HasCardState::selectBalance(ATM&)       { std::cout << "  enter pin first\n"; }
void HasCardState::cancel(ATM& atm) {
    std::cout << "  cancelled — card ejected\n";
    atm.setState(std::make_unique<IdleState>());
}

// ------------- Authenticated -------------
void AuthenticatedState::insertCard(ATM&, const Card&)   { std::cout << "  finish current session first\n"; }
void AuthenticatedState::enterPin(ATM&, const std::string&) { std::cout << "  already authenticated\n"; }
void AuthenticatedState::selectWithdraw(ATM& atm, int amount) {
    if (amount <= 0) { std::cout << "  invalid amount\n"; return; }
    if (!atm.dispenser().canDispense(amount)) {
        std::cout << "  cannot dispense " << amount << " (denominations / inventory)\n";
        return;
    }
    if (!atm.bank().debit(atm.card(), amount)) {
        std::cout << "  insufficient funds\n";
        return;
    }
    auto plan = atm.dispenser().dispense(amount);
    std::cout << "  dispensed " << amount << " as: ";
    for (const auto& [d, c] : plan) std::cout << c << "x" << d << " ";
    std::cout << '\n';
}
void AuthenticatedState::selectBalance(ATM& atm) {
    std::cout << "  balance = " << atm.bank().getBalance(atm.card()) << '\n';
}
void AuthenticatedState::cancel(ATM& atm) {
    std::cout << "  session ended — card ejected\n";
    atm.setState(std::make_unique<IdleState>());
}

// ------------- OutOfService -------------
void OutOfServiceState::insertCard(ATM&, const Card&) { std::cout << "  ATM out of service\n"; }
void OutOfServiceState::enterPin(ATM&, const std::string&)  { std::cout << "  ATM out of service\n"; }
void OutOfServiceState::selectWithdraw(ATM&, int) { std::cout << "  ATM out of service\n"; }
void OutOfServiceState::selectBalance(ATM&)       { std::cout << "  ATM out of service\n"; }
void OutOfServiceState::cancel(ATM&)              { /* nothing */ }
