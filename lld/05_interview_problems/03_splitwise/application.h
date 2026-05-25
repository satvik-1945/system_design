#pragma once
#include "ledger.h"
#include "split.h"
#include <map>
#include <memory>
#include <string>

class Application {
public:
    void addUser(const User& u);

    Expense addExpense(const std::string& payerId,
                       double total,
                       const std::vector<std::string>& participantIds,
                       const std::vector<double>& shares,
                       const SplitStrategy& strategy,
                       const std::string& description);

    void showAllBalances() const;
    void showUserNet(const std::string& userId) const;
    void showPairwise(const std::string& aId, const std::string& bId) const;
    void showSimplified() const;

private:
    std::map<std::string, User>   users_;
    Ledger                        ledger_;
    int                           nextExpenseId_ = 1;
};
