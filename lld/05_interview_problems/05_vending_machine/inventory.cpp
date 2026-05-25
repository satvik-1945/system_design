#include "inventory.h"
#include <iostream>
#include <optional>

void Inventory::addSlot(const Item& item, int count) {
    slots_[item.code] = {item, count};
}

void Inventory::restock(const std::string& code, int count) {
    auto it = slots_.find(code);
    if (it != slots_.end()) it->second.second += count;
}

std::optional<Item> Inventory::get(const std::string& code) const {
    auto it = slots_.find(code);
    if (it == slots_.end()) return std::nullopt;
    return it->second.first;
}

bool Inventory::inStock(const std::string& code) const {
    auto it = slots_.find(code);
    return it != slots_.end() && it->second.second > 0;
}

void Inventory::decrement(const std::string& code) {
    auto it = slots_.find(code);
    if (it != slots_.end() && it->second.second > 0) it->second.second--;
}

bool Inventory::allEmpty() const {
    for (const auto& [_, p] : slots_) if (p.second > 0) return false;
    return true;
}

void Inventory::print() const {
    std::cout << "  inventory:\n";
    for (const auto& [code, p] : slots_) {
        std::cout << "    " << code << " " << p.first.name
                  << " price=" << p.first.price << " stock=" << p.second << '\n';
    }
}
