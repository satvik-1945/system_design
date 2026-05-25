#pragma once
#include "user.h"
#include <map>
#include <string>

struct Expense {
    int                     id;
    User                    paidBy;
    double                  total;
    std::map<User, double>  shares;          // user -> amount owed (sums to total)
    std::string             description;
};
