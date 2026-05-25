#pragma once
#include "item.h"
#include <map>
#include <optional>

class Inventory {
public:
    void addSlot(const Item& item, int count);
    void restock(const std::string& code, int count);
    std::optional<Item> get(const std::string& code) const;
    bool inStock(const std::string& code) const;
    void decrement(const std::string& code);
    bool allEmpty() const;
    void print() const;

private:
    std::map<std::string, std::pair<Item, int>> slots_;   // code -> (item, count)
};
