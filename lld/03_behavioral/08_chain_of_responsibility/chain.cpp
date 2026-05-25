// Chain of Responsibility — HTTP middleware-like pipeline.
//
// Build:  g++ -std=c++17 -O2 -Wall chain.cpp -o chain && ./chain

#include <iostream>
#include <string>

struct Request {
    std::string token;
    std::string user;
    bool failed = false;
    std::string failureReason;

    bool hasToken() const { return !token.empty(); }
    bool userOverLimit() const { return user == "spammer"; }
    void fail(const std::string& why) { failed = true; failureReason = why; }
};

class Handler {
protected:
    Handler* next_ = nullptr;
public:
    virtual ~Handler() = default;
    Handler* setNext(Handler* n) { next_ = n; return n; }
    virtual void handle(Request& r) {
        if (!r.failed && next_) next_->handle(r);
    }
};

class AuthHandler : public Handler {
public:
    void handle(Request& r) override {
        std::cout << "  [auth] token=" << (r.hasToken() ? "yes" : "no") << '\n';
        if (!r.hasToken()) { r.fail("no token"); return; }
        Handler::handle(r);
    }
};

class RateLimitHandler : public Handler {
public:
    void handle(Request& r) override {
        std::cout << "  [rate-limit] user=" << r.user << '\n';
        if (r.userOverLimit()) { r.fail("rate limited"); return; }
        Handler::handle(r);
    }
};

class LoggingHandler : public Handler {
public:
    void handle(Request& r) override {
        std::cout << "  [log] handling request from " << r.user << '\n';
        Handler::handle(r);
    }
};

class TerminalHandler : public Handler {
public:
    void handle(Request& r) override {
        std::cout << "  [app] request fulfilled for " << r.user << '\n';
        // no next
        (void)r;
    }
};

int main() {
    AuthHandler        a;
    RateLimitHandler   rl;
    LoggingHandler     log;
    TerminalHandler    app;

    a.setNext(&rl)->setNext(&log)->setNext(&app);

    auto run = [&](Request r){
        std::cout << "-- request user=" << r.user << " token='" << r.token << "' --\n";
        a.handle(r);
        if (r.failed) std::cout << "  REJECTED: " << r.failureReason << '\n';
    };

    run({"abc", "alice", false, ""});
    run({"",    "alice", false, ""});
    run({"abc", "spammer", false, ""});
}
