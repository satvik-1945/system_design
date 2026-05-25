#pragma once
#include "card.h"
#include <string>

class ATM;

class ATMState {
public:
    virtual ~ATMState() = default;
    virtual void insertCard(ATM& atm, const Card& c)  = 0;
    virtual void enterPin(ATM& atm, const std::string& pin) = 0;
    virtual void selectWithdraw(ATM& atm, int amount) = 0;
    virtual void selectBalance(ATM& atm)              = 0;
    virtual void cancel(ATM& atm)                     = 0;
    virtual const char* name() const = 0;
};

class IdleState         : public ATMState { public:
    void insertCard(ATM& atm, const Card& c) override;
    void enterPin(ATM&, const std::string&) override;
    void selectWithdraw(ATM&, int) override;
    void selectBalance(ATM&) override;
    void cancel(ATM&) override;
    const char* name() const override { return "Idle"; }
};

class HasCardState      : public ATMState { public:
    void insertCard(ATM&, const Card&) override;
    void enterPin(ATM& atm, const std::string& pin) override;
    void selectWithdraw(ATM&, int) override;
    void selectBalance(ATM&) override;
    void cancel(ATM& atm) override;
    const char* name() const override { return "HasCard"; }
};

class AuthenticatedState : public ATMState { public:
    void insertCard(ATM&, const Card&) override;
    void enterPin(ATM&, const std::string&) override;
    void selectWithdraw(ATM& atm, int amount) override;
    void selectBalance(ATM& atm) override;
    void cancel(ATM& atm) override;
    const char* name() const override { return "Authenticated"; }
};

class OutOfServiceState : public ATMState { public:
    void insertCard(ATM&, const Card&) override;
    void enterPin(ATM&, const std::string&) override;
    void selectWithdraw(ATM&, int) override;
    void selectBalance(ATM&) override;
    void cancel(ATM&) override;
    const char* name() const override { return "OutOfService"; }
};
