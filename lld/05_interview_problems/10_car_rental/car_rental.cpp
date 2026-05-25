// Car Rental — single-file demo.
//
// Build:  g++ -std=c++17 -O2 -Wall car_rental.cpp -o car_rental && ./car_rental

#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <string>
#include <vector>

enum class CarType { Economy, Sedan, SUV };
const char* carTypeName(CarType t) {
    switch (t) { case CarType::Economy: return "Economy";
                 case CarType::Sedan:   return "Sedan";
                 case CarType::SUV:     return "SUV"; }
    return "?";
}

struct Customer { std::string id, name; };
struct Car      { std::string id, model; CarType type; std::string storeId; };

// Date as int day for brevity (e.g. 1, 2, 3 ... days since epoch).
struct DateRange { int from, to; };
inline bool overlaps(const DateRange& a, const DateRange& b) {
    return a.from < b.to && b.from < a.to;
}

enum class ResStatus { Confirmed, PickedUp, Returned, Cancelled };
struct Reservation {
    std::string id, customerId, carId;
    DateRange   range;
    double      totalPrice = 0;
    ResStatus   status = ResStatus::Confirmed;
};

class PricingStrategy {
public:
    virtual ~PricingStrategy() = default;
    virtual double dailyRate(CarType t) const = 0;
};
class StandardPricing : public PricingStrategy {
public:
    double dailyRate(CarType t) const override {
        switch (t) {
            case CarType::Economy: return 1500;
            case CarType::Sedan:   return 2500;
            case CarType::SUV:     return 4000;
        }
        return 0;
    }
};

class RentalService {
    std::map<std::string, Car>          cars_;
    std::map<std::string, Reservation>  reservations_;
    int                                 nextResId_ = 1;
    std::unique_ptr<PricingStrategy>    pricing_;
    std::mutex                          mu_;

    bool isCarAvailable(const std::string& carId, DateRange r) {
        for (const auto& [_, res] : reservations_) {
            if (res.carId == carId
                && (res.status == ResStatus::Confirmed || res.status == ResStatus::PickedUp)
                && overlaps(res.range, r)) return false;
        }
        return true;
    }

public:
    explicit RentalService(std::unique_ptr<PricingStrategy> p) : pricing_(std::move(p)) {}

    void addCar(const Car& c) { std::lock_guard<std::mutex> lk(mu_); cars_[c.id] = c; }

    std::vector<Car> search(CarType t, DateRange r) {
        std::lock_guard<std::mutex> lk(mu_);
        std::vector<Car> out;
        for (const auto& [_, c] : cars_)
            if (c.type == t && isCarAvailable(c.id, r)) out.push_back(c);
        return out;
    }

    Reservation book(const std::string& custId, const std::string& carId, DateRange r) {
        std::lock_guard<std::mutex> lk(mu_);
        auto it = cars_.find(carId);
        if (it == cars_.end()) throw std::invalid_argument("unknown car");
        if (!isCarAvailable(carId, r)) throw std::runtime_error("car unavailable for range");
        Reservation res;
        res.id          = "R" + std::to_string(nextResId_++);
        res.customerId  = custId;
        res.carId       = carId;
        res.range       = r;
        int days = std::max(1, r.to - r.from);
        res.totalPrice  = days * pricing_->dailyRate(it->second.type);
        reservations_[res.id] = res;
        std::cout << "  booked " << res.id << " car=" << carId
                  << " " << r.from << "->" << r.to
                  << " $" << res.totalPrice << '\n';
        return res;
    }

    void cancel(const std::string& resId) {
        std::lock_guard<std::mutex> lk(mu_);
        auto it = reservations_.find(resId);
        if (it == reservations_.end()) return;
        it->second.status = ResStatus::Cancelled;
        std::cout << "  cancelled " << resId << '\n';
    }

    void pickup(const std::string& resId) {
        std::lock_guard<std::mutex> lk(mu_);
        auto it = reservations_.find(resId);
        if (it == reservations_.end()) return;
        it->second.status = ResStatus::PickedUp;
        std::cout << "  picked up " << resId << '\n';
    }

    void returnCar(const std::string& resId) {
        std::lock_guard<std::mutex> lk(mu_);
        auto it = reservations_.find(resId);
        if (it == reservations_.end()) return;
        it->second.status = ResStatus::Returned;
        std::cout << "  returned " << resId << '\n';
    }
};

int main() {
    RentalService svc(std::make_unique<StandardPricing>());
    svc.addCar({"C1", "Maruti Swift", CarType::Economy, "WH"});
    svc.addCar({"C2", "Honda City",   CarType::Sedan,   "WH"});
    svc.addCar({"C3", "Tata Harrier", CarType::SUV,     "WH"});

    auto cars = svc.search(CarType::Sedan, {1, 4});
    std::cout << "found " << cars.size() << " sedan(s) for days 1-4\n";

    auto r1 = svc.book("alice", "C2", {1, 4});
    try {
        svc.book("bob",   "C2", {3, 5});
    } catch (const std::exception& e) {
        std::cout << "  conflict: " << e.what() << '\n';
    }
    svc.book("bob",   "C2", {5, 8});  // doesn't overlap

    svc.pickup(r1.id);
    svc.returnCar(r1.id);
}
