// Template Method — beverages + data exporter (with hook).
//
// Build:  g++ -std=c++17 -O2 -Wall template.cpp -o template_demo && ./template_demo

#include <iostream>
#include <string>
#include <vector>

// ====================================================================
// 1. Caffeine beverage
// ====================================================================
class CaffeineBeverage {
public:
    virtual ~CaffeineBeverage() = default;

    // template method — skeleton is locked
    void prepare() {
        boilWater();
        brew();
        pourIntoCup();
        if (wantsCondiments()) addCondiments();
    }

protected:
    void boilWater()   { std::cout << "  boiling water\n"; }
    void pourIntoCup() { std::cout << "  pouring into cup\n"; }
    virtual void brew()           = 0;
    virtual void addCondiments()  = 0;

    // hook — overridable, with default
    virtual bool wantsCondiments() { return true; }
};

class Coffee : public CaffeineBeverage {
protected:
    void brew()          override { std::cout << "  dripping coffee\n"; }
    void addCondiments() override { std::cout << "  adding milk + sugar\n"; }
};

class Tea : public CaffeineBeverage {
protected:
    void brew()          override { std::cout << "  steeping tea\n"; }
    void addCondiments() override { std::cout << "  adding lemon\n"; }
};

class BlackCoffee : public Coffee {
protected:
    bool wantsCondiments() override { return false; }   // hook overridden
};

// ====================================================================
// 2. Data exporter (more realistic — fixed pipeline, varying format)
// ====================================================================
struct Row { int id; std::string name; double amount; };

class DataExporter {
public:
    virtual ~DataExporter() = default;
    void exportData(const std::vector<Row>& rows) {
        std::cout << "  -- begin export --\n";
        std::cout << header();
        for (const auto& r : rows) std::cout << format(r);
        std::cout << footer();
        std::cout << "  -- end export --\n";
    }

protected:
    virtual std::string header()                = 0;
    virtual std::string format(const Row& r)    = 0;
    virtual std::string footer() { return ""; }   // hook
};

class CsvExporter : public DataExporter {
protected:
    std::string header() override { return "id,name,amount\n"; }
    std::string format(const Row& r) override {
        return std::to_string(r.id) + "," + r.name + "," + std::to_string(r.amount) + "\n";
    }
};

class JsonExporter : public DataExporter {
    bool first_ = true;
protected:
    std::string header() override { first_ = true; return "[\n"; }
    std::string format(const Row& r) override {
        std::string out = (first_ ? "" : ",\n");
        first_ = false;
        out += "  {\"id\":" + std::to_string(r.id)
             + ",\"name\":\"" + r.name + "\""
             + ",\"amount\":" + std::to_string(r.amount) + "}";
        return out;
    }
    std::string footer() override { return "\n]\n"; }
};

int main() {
    std::cout << "-- Coffee --\n";   Coffee().prepare();
    std::cout << "-- Tea --\n";      Tea().prepare();
    std::cout << "-- Black coffee (no condiments) --\n"; BlackCoffee().prepare();

    std::vector<Row> rows = {
        {1, "alex", 49.99},
        {2, "bani", 12.50},
        {3, "chen", 199.00},
    };

    std::cout << "\nCSV:\n";
    CsvExporter().exportData(rows);

    std::cout << "\nJSON:\n";
    JsonExporter().exportData(rows);
}
