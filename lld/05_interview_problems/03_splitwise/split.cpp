#include "split.h"
#include <cmath>
#include <stdexcept>

static constexpr double EPS = 1e-6;

std::map<User, double> EqualSplit::compute(double total,
    const std::vector<User>& participants,
    const std::vector<double>& /*shares*/) const
{
    if (participants.empty()) throw std::invalid_argument("no participants");
    std::map<User, double> out;
    double share = total / static_cast<double>(participants.size());
    double allocated = 0;
    for (size_t i = 0; i + 1 < participants.size(); ++i) {
        out[participants[i]] = std::round(share * 100.0) / 100.0;
        allocated += out[participants[i]];
    }
    // Last person absorbs rounding so the splits sum exactly to `total`.
    out[participants.back()] = total - allocated;
    return out;
}

std::map<User, double> ExactSplit::compute(double total,
    const std::vector<User>& participants,
    const std::vector<double>& shares) const
{
    if (participants.size() != shares.size())
        throw std::invalid_argument("participants and shares size mismatch");
    double sum = 0;
    for (double s : shares) sum += s;
    if (std::abs(sum - total) > EPS)
        throw std::invalid_argument("exact shares must sum to total");
    std::map<User, double> out;
    for (size_t i = 0; i < participants.size(); ++i) out[participants[i]] = shares[i];
    return out;
}

std::map<User, double> PercentSplit::compute(double total,
    const std::vector<User>& participants,
    const std::vector<double>& shares) const
{
    if (participants.size() != shares.size())
        throw std::invalid_argument("participants and shares size mismatch");
    double sumPct = 0;
    for (double p : shares) sumPct += p;
    if (std::abs(sumPct - 100.0) > EPS)
        throw std::invalid_argument("percentages must sum to 100");
    std::map<User, double> out;
    double allocated = 0;
    for (size_t i = 0; i + 1 < participants.size(); ++i) {
        double a = std::round(total * shares[i] / 100.0 * 100.0) / 100.0;
        out[participants[i]] = a;
        allocated += a;
    }
    out[participants.back()] = total - allocated;
    return out;
}
