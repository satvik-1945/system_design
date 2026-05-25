// DRY — Don't Repeat Yourself
//
// Build:  g++ -std=c++17 -O2 -Wall dry_example.cpp -o dry && ./dry
//
// Tax logic lived in four places. We move it to a single home.

#include <iostream>

namespace bad {
    double regularPrice(double p) { return p + p * 0.18; }
    double premiumPrice(double p) { return p + p * 0.18; }
    double vipPrice(double p)     { return p + p * 0.18; }
}

namespace good {
    constexpr double GST_RATE = 0.18;
    double withTax(double p) { return p + p * GST_RATE; }

    double regularPrice(double p) { return withTax(p); }
    double premiumPrice(double p) { return withTax(p) * 0.90; }
    double vipPrice(double p)     { return withTax(p) * 0.80; }
}

int main() {
    std::cout << "regular: " << good::regularPrice(1000) << '\n';
    std::cout << "premium: " << good::premiumPrice(1000) << '\n';
    std::cout << "vip:     " << good::vipPrice(1000)     << '\n';
}
