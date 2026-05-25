// DIP — Dependency Inversion Principle
//
// Build:  g++ -std=c++17 -O2 -Wall dip_example.cpp -o dip && ./dip
//
// High-level OrderService depends on the abstract Database, NOT on a
// concrete MySQLDatabase. We can swap implementations or inject a mock.

#include <iostream>
#include <string>

class Database {
public:
    virtual ~Database() = default;
    virtual void save(const std::string& key, const std::string& val) = 0;
};

class MySQLDatabase : public Database {
public:
    void save(const std::string& k, const std::string& v) override {
        std::cout << "[MySQL] " << k << " => " << v << '\n';
    }
};

class PostgresDatabase : public Database {
public:
    void save(const std::string& k, const std::string& v) override {
        std::cout << "[Postgres] " << k << " => " << v << '\n';
    }
};

class InMemoryMockDatabase : public Database {
public:
    void save(const std::string& k, const std::string& v) override {
        std::cout << "[Mock] saved " << k << '=' << v << '\n';
    }
};

// High-level module — depends on the abstraction, never on the concrete.
class OrderService {
    Database& db_;
public:
    explicit OrderService(Database& db) : db_(db) {}
    void placeOrder(int orderId, const std::string& payload) {
        // ... business logic ...
        db_.save("order:" + std::to_string(orderId), payload);
    }
};

int main() {
    MySQLDatabase             mysql;
    PostgresDatabase          pg;
    InMemoryMockDatabase      mock;

    OrderService prod(mysql);    prod.placeOrder(1, "tshirt x2");
    OrderService dr(pg);         dr.placeOrder(2, "book x1");
    OrderService unitTest(mock); unitTest.placeOrder(3, "test-order");
}
