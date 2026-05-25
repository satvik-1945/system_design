// Observer — stock ticker with multiple alerters.
//
// Build:  g++ -std=c++17 -O2 -Wall observer.cpp -o observer && ./observer

#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class IPriceObserver {
public:
    virtual ~IPriceObserver() = default;
    virtual void onPriceChange(const std::string& symbol, double price) = 0;
};

class Stock {
    std::string                  symbol_;
    double                       price_ = 0;
    std::vector<IPriceObserver*> observers_;
public:
    explicit Stock(std::string s) : symbol_(std::move(s)) {}

    void subscribe(IPriceObserver* o) {
        observers_.push_back(o);
    }
    void unsubscribe(IPriceObserver* o) {
        observers_.erase(std::remove(observers_.begin(), observers_.end(), o),
                         observers_.end());
    }
    void setPrice(double p) {
        price_ = p;
        notify();
    }
private:
    void notify() {
        for (auto* o : observers_) o->onPriceChange(symbol_, price_);
    }
};

class EmailAlert : public IPriceObserver {
    std::string to_;
public:
    explicit EmailAlert(std::string to) : to_(std::move(to)) {}
    void onPriceChange(const std::string& sym, double p) override {
        std::cout << "[Email->" << to_ << "] " << sym << " = $" << p << '\n';
    }
};

class SmsAlert : public IPriceObserver {
    std::string number_;
public:
    explicit SmsAlert(std::string n) : number_(std::move(n)) {}
    void onPriceChange(const std::string& sym, double p) override {
        std::cout << "[SMS->" << number_ << "] " << sym << " = $" << p << '\n';
    }
};

class PriceLogger : public IPriceObserver {
public:
    void onPriceChange(const std::string& sym, double p) override {
        std::cout << "[Log] " << sym << " price=" << p << '\n';
    }
};

int main() {
    Stock aapl("AAPL");

    EmailAlert  e("alex@example.com");
    SmsAlert    s("+91-99999-00000");
    PriceLogger l;

    aapl.subscribe(&e);
    aapl.subscribe(&s);
    aapl.subscribe(&l);

    std::cout << "--- price tick 1 ---\n";
    aapl.setPrice(150.00);

    std::cout << "\n--- unsubscribe SMS ---\n";
    aapl.unsubscribe(&s);

    std::cout << "\n--- price tick 2 ---\n";
    aapl.setPrice(151.25);
}
