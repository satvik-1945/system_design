#include "bank.h"

void FakeBank::addAccount(const std::string& number,
                          const std::string& pin, double balance) {
    accounts_[number] = {pin, balance};
}

bool FakeBank::verifyPin(const Card& c, const std::string& pin) {
    auto it = accounts_.find(c.number);
    return it != accounts_.end() && it->second.pin == pin;
}

double FakeBank::getBalance(const Card& c) {
    auto it = accounts_.find(c.number);
    if (it == accounts_.end()) return 0;
    return it->second.balance;
}

bool FakeBank::debit(const Card& c, double amount) {
    auto it = accounts_.find(c.number);
    if (it == accounts_.end()) return false;
    if (it->second.balance < amount) return false;
    it->second.balance -= amount;
    return true;
}

void FakeBank::credit(const Card& c, double amount) {
    auto it = accounts_.find(c.number);
    if (it == accounts_.end()) return;
    it->second.balance += amount;
}
