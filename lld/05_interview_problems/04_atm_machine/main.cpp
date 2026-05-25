#include "atm.h"
#include <iostream>

int main() {
    FakeBank bank;
    bank.addAccount("4111-2222", "1234", 5000.0);
    bank.addAccount("5500-9000", "0000", 200.0);

    CashDispenser dispenser(std::make_unique<LargestFirstStrategy>());
    dispenser.setInventory({{100, 20}, {500, 10}, {2000, 5}});

    ATM atm(bank, std::move(dispenser));

    Card alice{"4111-2222", "Alice"};
    Card bob  {"5500-9000", "Bob"};

    std::cout << "-- Alice withdraws 2700 --\n";
    atm.insertCard(alice);
    atm.enterPin("1234");
    atm.selectBalance();
    atm.selectWithdraw(2700);
    atm.selectBalance();
    atm.cancel();

    std::cout << "\n-- Bob has wrong pin twice --\n";
    atm.insertCard(bob);
    atm.enterPin("9999");
    atm.enterPin("8888");
    atm.cancel();

    std::cout << "\n-- Bob tries to withdraw 1000 (insufficient funds: 200) --\n";
    atm.insertCard(bob);
    atm.enterPin("0000");
    atm.selectWithdraw(1000);
    atm.cancel();

    std::cout << "\n-- Alice tries to withdraw 50 (no 50-rupee notes) --\n";
    atm.insertCard(alice);
    atm.enterPin("1234");
    atm.selectWithdraw(50);
    atm.cancel();
}
