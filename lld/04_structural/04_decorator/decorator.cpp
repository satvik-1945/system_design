// Decorator — DataSource with encryption + compression, plus Pizza toppings.
//
// Build:  g++ -std=c++17 -O2 -Wall decorator.cpp -o decorator && ./decorator

#include <iostream>
#include <memory>
#include <string>
#include <utility>

// ====================================================================
// 1. DataSource decorators
// ====================================================================
class IDataSource {
public:
    virtual ~IDataSource() = default;
    virtual void writeData(const std::string& data) = 0;
};

class FileDataSource : public IDataSource {
    std::string path_;
public:
    explicit FileDataSource(std::string p) : path_(std::move(p)) {}
    void writeData(const std::string& data) override {
        std::cout << "[file " << path_ << "] " << data << '\n';
    }
};

class DataSourceDecorator : public IDataSource {
protected:
    std::unique_ptr<IDataSource> wrapped_;
public:
    explicit DataSourceDecorator(std::unique_ptr<IDataSource> w) : wrapped_(std::move(w)) {}
    void writeData(const std::string& data) override { wrapped_->writeData(data); }
};

class EncryptionDecorator : public DataSourceDecorator {
public:
    using DataSourceDecorator::DataSourceDecorator;
    void writeData(const std::string& data) override {
        DataSourceDecorator::writeData("ENC(" + data + ")");
    }
};

class CompressionDecorator : public DataSourceDecorator {
public:
    using DataSourceDecorator::DataSourceDecorator;
    void writeData(const std::string& data) override {
        DataSourceDecorator::writeData("ZIP(" + data + ")");
    }
};

class LoggingDecorator : public DataSourceDecorator {
public:
    using DataSourceDecorator::DataSourceDecorator;
    void writeData(const std::string& data) override {
        std::cout << "  [log] write of size " << data.size() << '\n';
        DataSourceDecorator::writeData(data);
    }
};

// ====================================================================
// 2. Pizza toppings (the textbook example)
// ====================================================================
class Pizza {
public:
    virtual ~Pizza() = default;
    virtual std::string description() const = 0;
    virtual double      cost() const = 0;
};

class PlainPizza : public Pizza {
public:
    std::string description() const override { return "plain pizza"; }
    double      cost()        const override { return 200.0; }
};

class ToppingDecorator : public Pizza {
protected:
    std::unique_ptr<Pizza> base_;
public:
    explicit ToppingDecorator(std::unique_ptr<Pizza> p) : base_(std::move(p)) {}
};

class Cheese : public ToppingDecorator {
public:
    using ToppingDecorator::ToppingDecorator;
    std::string description() const override { return base_->description() + " + cheese"; }
    double      cost()        const override { return base_->cost() + 50.0; }
};

class Olives : public ToppingDecorator {
public:
    using ToppingDecorator::ToppingDecorator;
    std::string description() const override { return base_->description() + " + olives"; }
    double      cost()        const override { return base_->cost() + 30.0; }
};

class Mushrooms : public ToppingDecorator {
public:
    using ToppingDecorator::ToppingDecorator;
    std::string description() const override { return base_->description() + " + mushrooms"; }
    double      cost()        const override { return base_->cost() + 40.0; }
};

int main() {
    std::cout << "-- DataSource decorators --\n";
    auto raw     = std::make_unique<FileDataSource>("out.bin");
    auto enc     = std::make_unique<EncryptionDecorator>(std::move(raw));
    auto encZip  = std::make_unique<CompressionDecorator>(std::move(enc));
    auto stack   = std::make_unique<LoggingDecorator>(std::move(encZip));
    stack->writeData("hello world");

    std::cout << "\n-- Pizza --\n";
    std::unique_ptr<Pizza> p = std::make_unique<PlainPizza>();
    p = std::make_unique<Cheese>(std::move(p));
    p = std::make_unique<Olives>(std::move(p));
    p = std::make_unique<Mushrooms>(std::move(p));
    std::cout << p->description() << " = " << p->cost() << '\n';
}
