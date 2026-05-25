#pragma once
#include "card.h"
#include <map>
#include <string>

class BankService {
public:
    virtual ~BankService() = default;
    virtual bool   verifyPin(const Card& c, const std::string& pin) = 0;
    virtual double getBalance(const Card& c) = 0;
    virtual bool   debit(const Card& c, double amount) = 0;
    virtual void   credit(const Card& c, double amount) = 0;
};

class FakeBank : public BankService {
public:
    void addAccount(const std::string& number, const std::string& pin, double balance);
    bool   verifyPin(const Card& c, const std::string& pin) override;
    double getBalance(const Card& c) override;
    bool   debit(const Card& c, double amount) override;
    void   credit(const Card& c, double amount) override;
private:
    struct Account { std::string pin; double balance; };
    std::map<std::string, Account> accounts_;
};
