#pragma once
#include "user.h"
#include <map>
#include <memory>
#include <vector>

class SplitStrategy {
public:
    virtual ~SplitStrategy() = default;
    // Returns map of user -> amount owed (sums to `total`).
    // `shares` is interpreted differently per strategy.
    virtual std::map<User, double> compute(
        double total,
        const std::vector<User>& participants,
        const std::vector<double>& shares) const = 0;
    virtual const char* name() const = 0;
};

class EqualSplit : public SplitStrategy {
public:
    std::map<User, double> compute(double total,
        const std::vector<User>& participants,
        const std::vector<double>& shares) const override;
    const char* name() const override { return "equal"; }
};

class ExactSplit : public SplitStrategy {
public:
    std::map<User, double> compute(double total,
        const std::vector<User>& participants,
        const std::vector<double>& shares) const override;
    const char* name() const override { return "exact"; }
};

class PercentSplit : public SplitStrategy {
public:
    std::map<User, double> compute(double total,
        const std::vector<User>& participants,
        const std::vector<double>& shares) const override;
    const char* name() const override { return "percent"; }
};
