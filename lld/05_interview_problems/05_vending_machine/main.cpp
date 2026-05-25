#include "vending_machine.h"
#include <iostream>

int main() {
    Inventory inv;
    inv.addSlot({"A1", "Chips",      35}, 2);
    inv.addSlot({"A2", "Chocolate",  50}, 1);
    inv.addSlot({"A3", "Soda",       80}, 3);

    CashRegister reg;
    reg.deposit(1, 10);
    reg.deposit(2, 5);
    reg.deposit(5, 10);
    reg.deposit(10, 5);
    reg.deposit(20, 5);

    VendingMachine vm(std::move(inv), std::move(reg));

    std::cout << "-- buy chips with exact change --\n";
    vm.insertCoin(20);
    vm.insertCoin(10);
    vm.insertCoin(5);
    vm.selectItem("A1");

    std::cout << "\n-- buy chocolate, get change --\n";
    vm.insertCoin(50);
    vm.insertCoin(20);
    vm.selectItem("A2");        // costs 50, change = 20

    std::cout << "\n-- cancel mid-purchase --\n";
    vm.insertCoin(20);
    vm.cancel();

    std::cout << "\n-- not enough money --\n";
    vm.insertCoin(20);
    vm.selectItem("A3");
    vm.cancel();

    std::cout << "\n-- buy 3 sodas to empty soda slot, then last chips --\n";
    for (int i = 0; i < 3; ++i) {
        vm.insertCoin(20);
        vm.insertCoin(20);
        vm.insertCoin(20);
        vm.insertCoin(20);
        vm.selectItem("A3");
    }
    vm.insertCoin(20); vm.insertCoin(20);
    vm.selectItem("A1");
}
