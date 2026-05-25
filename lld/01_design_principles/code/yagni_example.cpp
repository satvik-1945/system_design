// YAGNI — You Aren't Gonna Need It
//
// Build:  g++ -std=c++17 -O2 -Wall yagni_example.cpp -o yagni && ./yagni
//
// We have ONE payment provider. Don't build a registry, router, and config
// loader for the four providers we don't have yet.

#include <iostream>

class StripePayment {
public:
    void pay(double amount) {
        std::cout << "[Stripe] charged $" << amount << '\n';
    }
};

class CheckoutService {
    StripePayment stripe_;
public:
    void checkout(double amount) { stripe_.pay(amount); }
};

int main() {
    CheckoutService co;
    co.checkout(49.99);
}
