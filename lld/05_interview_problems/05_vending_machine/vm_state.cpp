#include "vm_state.h"
#include "vending_machine.h"
#include <iostream>
#include <memory>

// ----- Idle -----
void IdleState::insertCoin(VendingMachine& vm, int value) {
    vm.cashRegister().deposit(value, 1);
    vm.credit() += value;
    std::cout << "  inserted " << value << " (credit=" << vm.credit() << ")\n";
    vm.setState(std::make_unique<HasMoneyState>());
}
void IdleState::selectItem(VendingMachine&, const std::string&) {
    std::cout << "  insert money first\n";
}
void IdleState::cancel(VendingMachine&) { /* nothing inserted */ }

// ----- HasMoney -----
void HasMoneyState::insertCoin(VendingMachine& vm, int value) {
    vm.cashRegister().deposit(value, 1);
    vm.credit() += value;
    std::cout << "  inserted " << value << " (credit=" << vm.credit() << ")\n";
}
void HasMoneyState::selectItem(VendingMachine& vm, const std::string& code) {
    auto item = vm.inventory().get(code);
    if (!item) { std::cout << "  unknown code " << code << '\n'; return; }
    if (!vm.inventory().inStock(code)) {
        std::cout << "  out of stock\n";
        return;
    }
    if (vm.credit() < item->price) {
        std::cout << "  need " << (item->price - vm.credit()) << " more\n";
        return;
    }
    int change = vm.credit() - item->price;
    auto plan  = (change > 0) ? vm.cashRegister().makeChange(change)
                              : std::map<int,int>{};
    if (change > 0 && plan.empty()) {
        std::cout << "  cannot make exact change for " << change
                  << " — refunding " << vm.credit() << '\n';
        vm.credit() = 0;
        vm.setState(std::make_unique<IdleState>());
        return;
    }

    vm.inventory().decrement(code);
    vm.cashRegister().commitChange(plan);
    std::cout << "  dispensed " << item->name << " (" << code << ")";
    if (change > 0) {
        std::cout << " + change " << change << " as:";
        for (const auto& [d, c] : plan) std::cout << " " << c << "x" << d;
    }
    std::cout << '\n';

    vm.credit() = 0;
    if (vm.inventory().allEmpty()) vm.setState(std::make_unique<OutOfStockState>());
    else                            vm.setState(std::make_unique<IdleState>());
}
void HasMoneyState::cancel(VendingMachine& vm) {
    std::cout << "  refunded " << vm.credit() << '\n';
    vm.credit() = 0;
    vm.setState(std::make_unique<IdleState>());
}

// ----- OutOfStock -----
void OutOfStockState::insertCoin(VendingMachine& vm, int value) {
    std::cout << "  out of stock — refusing " << value << '\n';
}
void OutOfStockState::selectItem(VendingMachine&, const std::string&) {
    std::cout << "  out of stock\n";
}
void OutOfStockState::cancel(VendingMachine&) { /* nothing inserted */ }
