// Proxy — virtual, protection, caching variants.
//
// Build:  g++ -std=c++17 -O2 -Wall proxy.cpp -o proxy && ./proxy

#include <iostream>
#include <map>
#include <memory>
#include <string>

class IImage {
public:
    virtual ~IImage() = default;
    virtual void display() = 0;
};

class RealImage : public IImage {
    std::string filename_;
public:
    explicit RealImage(std::string f) : filename_(std::move(f)) {
        std::cout << "  [load] " << filename_ << " (expensive)\n";
    }
    void display() override { std::cout << "  [show] " << filename_ << '\n'; }
};

// Virtual proxy: lazy load on first use.
class LazyImageProxy : public IImage {
    std::string filename_;
    std::unique_ptr<RealImage> real_;
public:
    explicit LazyImageProxy(std::string f) : filename_(std::move(f)) {}
    void display() override {
        if (!real_) real_ = std::make_unique<RealImage>(filename_);
        real_->display();
    }
};

// Protection proxy: only "admin" can display secret images.
class ProtectedImageProxy : public IImage {
    std::string                 user_;
    std::unique_ptr<IImage>     wrapped_;
public:
    ProtectedImageProxy(std::unique_ptr<IImage> w, std::string user)
        : user_(std::move(user)), wrapped_(std::move(w)) {}
    void display() override {
        if (user_ != "admin") { std::cout << "  [denied] not admin\n"; return; }
        wrapped_->display();
    }
};

// Caching proxy: cache the result of an expensive function call.
class IComputeService {
public:
    virtual ~IComputeService() = default;
    virtual int compute(int x) = 0;
};
class RealComputeService : public IComputeService {
public:
    int compute(int x) override {
        std::cout << "  [compute] expensive: " << x << " * " << x << '\n';
        return x * x;
    }
};
class CachingComputeProxy : public IComputeService {
    std::unique_ptr<IComputeService> wrapped_;
    std::map<int, int>               cache_;
public:
    explicit CachingComputeProxy(std::unique_ptr<IComputeService> w) : wrapped_(std::move(w)) {}
    int compute(int x) override {
        auto it = cache_.find(x);
        if (it != cache_.end()) {
            std::cout << "  [cache] hit for " << x << '\n';
            return it->second;
        }
        int v = wrapped_->compute(x);
        cache_[x] = v;
        return v;
    }
};

int main() {
    std::cout << "-- Lazy proxy --\n";
    LazyImageProxy a("logo.png");
    std::cout << "  (constructed; nothing loaded yet)\n";
    a.display();
    a.display();

    std::cout << "\n-- Protection proxy --\n";
    ProtectedImageProxy guest(std::make_unique<RealImage>("secret.png"), "guest");
    ProtectedImageProxy admin(std::make_unique<RealImage>("secret2.png"), "admin");
    guest.display();
    admin.display();

    std::cout << "\n-- Caching proxy --\n";
    CachingComputeProxy svc(std::make_unique<RealComputeService>());
    std::cout << "  result: " << svc.compute(5) << '\n';
    std::cout << "  result: " << svc.compute(5) << '\n';
    std::cout << "  result: " << svc.compute(7) << '\n';
}
