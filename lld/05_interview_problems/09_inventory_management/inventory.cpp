// Inventory Management — single-file demo.
//
// Build:  g++ -std=c++17 -O2 -Wall inventory.cpp -o inventory && ./inventory

#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <string>
#include <vector>

struct Product   { std::string id; std::string name; double price; };
struct Warehouse { std::string id; std::string location; };

struct StockKey { std::string productId; std::string warehouseId; };
inline bool operator<(const StockKey& a, const StockKey& b) {
    return std::tie(a.productId, a.warehouseId) < std::tie(b.productId, b.warehouseId);
}

struct Stock { int available = 0; int reserved = 0; int reorderThreshold = 5; };

class ReorderObserver {
public:
    virtual ~ReorderObserver() = default;
    virtual void onLowStock(const std::string& productId,
                            const std::string& warehouseId, int available) = 0;
};

class EmailReorderObserver : public ReorderObserver {
public:
    void onLowStock(const std::string& p, const std::string& w, int a) override {
        std::cout << "  [REORDER] product=" << p << " warehouse=" << w
                  << " available=" << a << '\n';
    }
};

class InventoryService {
    std::map<StockKey, Stock>            stocks_;
    std::vector<ReorderObserver*>        observers_;
    std::mutex                           mu_;

    void notifyIfLow(const StockKey& k, const Stock& s) {
        if (s.available + s.reserved <= s.reorderThreshold) {
            for (auto* o : observers_)
                o->onLowStock(k.productId, k.warehouseId, s.available);
        }
    }

public:
    void subscribe(ReorderObserver* o) { observers_.push_back(o); }

    void setStock(const StockKey& k, int available, int threshold) {
        std::lock_guard<std::mutex> lk(mu_);
        stocks_[k] = {available, 0, threshold};
    }

    bool reserve(const StockKey& k, int qty) {
        std::lock_guard<std::mutex> lk(mu_);
        auto it = stocks_.find(k);
        if (it == stocks_.end() || it->second.available < qty) return false;
        it->second.available -= qty;
        it->second.reserved  += qty;
        std::cout << "  reserve " << qty << " of " << k.productId
                  << "@" << k.warehouseId
                  << " (avail=" << it->second.available
                  << " resv=" << it->second.reserved << ")\n";
        notifyIfLow(it->first, it->second);
        return true;
    }

    void release(const StockKey& k, int qty) {
        std::lock_guard<std::mutex> lk(mu_);
        auto it = stocks_.find(k);
        if (it == stocks_.end()) return;
        int r = std::min(qty, it->second.reserved);
        it->second.reserved  -= r;
        it->second.available += r;
        std::cout << "  release " << r << " of " << k.productId
                  << "@" << k.warehouseId << '\n';
    }

    bool ship(const StockKey& k, int qty) {
        std::lock_guard<std::mutex> lk(mu_);
        auto it = stocks_.find(k);
        if (it == stocks_.end() || it->second.reserved < qty) return false;
        it->second.reserved -= qty;
        std::cout << "  ship    " << qty << " of " << k.productId
                  << "@" << k.warehouseId << '\n';
        notifyIfLow(it->first, it->second);
        return true;
    }

    void restock(const StockKey& k, int qty) {
        std::lock_guard<std::mutex> lk(mu_);
        stocks_[k].available += qty;
        std::cout << "  restock " << qty << " of " << k.productId
                  << "@" << k.warehouseId << '\n';
    }

    int availableTotal(const std::string& productId) const {
        std::lock_guard<std::mutex> lk(const_cast<std::mutex&>(mu_));
        int total = 0;
        for (const auto& [k, s] : stocks_)
            if (k.productId == productId) total += s.available;
        return total;
    }
};

int main() {
    InventoryService inv;
    EmailReorderObserver emailer;
    inv.subscribe(&emailer);

    inv.setStock({"BOOK-001", "WH-NORTH"}, 10, 3);
    inv.setStock({"BOOK-001", "WH-SOUTH"},  4, 3);

    std::cout << "available BOOK-001 total: " << inv.availableTotal("BOOK-001") << '\n';

    inv.reserve({"BOOK-001", "WH-NORTH"}, 6);
    inv.reserve({"BOOK-001", "WH-NORTH"}, 5);   // expected: triggers low-stock
    inv.ship({"BOOK-001", "WH-NORTH"}, 5);
    inv.release({"BOOK-001", "WH-NORTH"}, 4);
    inv.restock({"BOOK-001", "WH-NORTH"}, 10);

    std::cout << "available BOOK-001 total: " << inv.availableTotal("BOOK-001") << '\n';
}
