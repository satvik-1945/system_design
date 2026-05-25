#include "scheduling.h"
#include <climits>

Elevator* NearestStrategy::pick(const std::vector<std::unique_ptr<Elevator>>& elevators,
                                int floor, Direction dir) {
    Elevator* best = nullptr;
    int bestCost = INT_MAX;
    for (const auto& e : elevators) {
        if (!e->isInService()) continue;
        int c = e->costForRequest(floor, dir);
        if (c < bestCost) { bestCost = c; best = e.get(); }
    }
    return best;
}

Elevator* RoundRobinStrategy::pick(const std::vector<std::unique_ptr<Elevator>>& elevators,
                                   int /*floor*/, Direction /*dir*/) {
    if (elevators.empty()) return nullptr;
    for (size_t tried = 0; tried < elevators.size(); ++tried) {
        auto* e = elevators[next_].get();
        next_ = (next_ + 1) % elevators.size();
        if (e->isInService()) return e;
    }
    return nullptr;
}
