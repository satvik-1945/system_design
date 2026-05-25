// Facade — Computer::start() and EcommerceCheckout.
//
// Build:  g++ -std=c++17 -O2 -Wall facade.cpp -o facade && ./facade

#include <iostream>
#include <string>
#include <vector>

// ====================================================================
// 1. Computer boot — minimalist textbook example
// ====================================================================
class CPU {
public:
    void freeze()         { std::cout << "  CPU freeze\n"; }
    void jump(long pos)   { std::cout << "  CPU jump 0x" << std::hex << pos << std::dec << '\n'; }
    void execute()        { std::cout << "  CPU execute\n"; }
};
class Memory {
public:
    void load(long pos, const std::vector<char>& data) {
        std::cout << "  MEM load " << data.size() << "B @ 0x"
                  << std::hex << pos << std::dec << '\n';
    }
};
class HardDrive {
public:
    std::vector<char> read(long lba, int size) {
        std::cout << "  HD read " << size << "B from " << lba << '\n';
        return std::vector<char>(size, 0);
    }
};

class Computer {
    CPU cpu_; Memory mem_; HardDrive hd_;
public:
    void start() {
        std::cout << "boot()\n";
        cpu_.freeze();
        auto boot = hd_.read(0, 512);
        mem_.load(0x7C00, boot);
        cpu_.jump(0x7C00);
        cpu_.execute();
    }
};

// ====================================================================
// 2. E-commerce checkout — realistic business orchestration
// ====================================================================
class Inventory {
public:
    bool reserve(const std::string& sku, int qty) {
        std::cout << "  inventory: reserve " << qty << " of " << sku << '\n';
        return true;
    }
    void release(const std::string& sku, int qty) {
        std::cout << "  inventory: release " << qty << " of " << sku << '\n';
    }
};

class Payment {
public:
    bool charge(const std::string& userId, double amount) {
        std::cout << "  payment: $" << amount << " from " << userId << '\n';
        return true;
    }
};

class Shipping {
public:
    std::string schedule(const std::string& userId, const std::string& sku) {
        std::cout << "  shipping: scheduled for user " << userId
                  << ", item " << sku << '\n';
        return "TRK-12345";
    }
};

class EmailService {
public:
    void sendOrderConfirmation(const std::string& userId, const std::string& trackingId) {
        std::cout << "  email: -> " << userId << " (tracking " << trackingId << ")\n";
    }
};

class EcommerceCheckout {       // facade
    Inventory    inv_;
    Payment      pay_;
    Shipping     ship_;
    EmailService email_;
public:
    bool checkout(const std::string& userId,
                  const std::string& sku, int qty, double amount) {
        std::cout << "checkout(user=" << userId << ", sku=" << sku
                  << ", qty=" << qty << ", amt=" << amount << ")\n";
        if (!inv_.reserve(sku, qty)) {
            std::cout << "  -> failed: out of stock\n";
            return false;
        }
        if (!pay_.charge(userId, amount)) {
            inv_.release(sku, qty);
            std::cout << "  -> failed: payment\n";
            return false;
        }
        std::string trk = ship_.schedule(userId, sku);
        email_.sendOrderConfirmation(userId, trk);
        std::cout << "  -> success\n";
        return true;
    }
};

int main() {
    std::cout << "-- Computer boot --\n";
    Computer().start();

    std::cout << "\n-- Ecommerce checkout --\n";
    EcommerceCheckout co;
    co.checkout("user_42", "BOOK-001", 1, 499.0);
}
