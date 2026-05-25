// Composite — file system tree.
//
// Build:  g++ -std=c++17 -O2 -Wall composite.cpp -o composite && ./composite

#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Component {
public:
    virtual ~Component() = default;
    virtual std::size_t size() const = 0;
    virtual void        print(int indent = 0) const = 0;
};

class File : public Component {
    std::string name_;
    std::size_t size_;
public:
    File(std::string n, std::size_t s) : name_(std::move(n)), size_(s) {}
    std::size_t size() const override { return size_; }
    void print(int indent) const override {
        std::cout << std::string(static_cast<size_t>(indent), ' ')
                  << "- " << name_ << " (" << size_ << "B)\n";
    }
};

class Folder : public Component {
    std::string                              name_;
    std::vector<std::unique_ptr<Component>>  children_;
public:
    explicit Folder(std::string n) : name_(std::move(n)) {}
    void add(std::unique_ptr<Component> c) { children_.push_back(std::move(c)); }
    std::size_t size() const override {
        std::size_t s = 0;
        for (const auto& c : children_) s += c->size();
        return s;
    }
    void print(int indent) const override {
        std::cout << std::string(static_cast<size_t>(indent), ' ')
                  << "+ " << name_ << " (" << size() << "B)\n";
        for (const auto& c : children_) c->print(indent + 2);
    }
};

int main() {
    auto root = std::make_unique<Folder>("/");
    auto src  = std::make_unique<Folder>("src");
    src->add(std::make_unique<File>("main.cpp", 1024));
    src->add(std::make_unique<File>("util.cpp",  512));
    root->add(std::move(src));
    root->add(std::make_unique<File>("README.md", 2048));

    auto docs = std::make_unique<Folder>("docs");
    docs->add(std::make_unique<File>("guide.pdf", 5'000'000));
    root->add(std::move(docs));

    root->print(0);
    std::cout << "total: " << root->size() << "B\n";
}
