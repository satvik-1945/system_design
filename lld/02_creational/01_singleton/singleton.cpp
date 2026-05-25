// Singleton — three implementations side by side.
//
// Build:  g++ -std=c++17 -O2 -Wall singleton.cpp -o singleton -pthread && ./singleton
//
// Use the Meyers' singleton (#3) by default. The first one is here to show
// what NOT to ship.

#include <atomic>
#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

// ---------- 1. Naive (UNSAFE in threaded code) ----------
class NaiveSingleton {
    static NaiveSingleton* instance_;
    int callCount_ = 0;
    NaiveSingleton() { std::cout << "[Naive] constructed\n"; }
public:
    static NaiveSingleton* getInstance() {
        if (!instance_) instance_ = new NaiveSingleton();   // race condition
        return instance_;
    }
    void touch() { ++callCount_; }
    int  count() const { return callCount_; }
};
NaiveSingleton* NaiveSingleton::instance_ = nullptr;

// ---------- 2. Mutex-locked (correct, slower) ----------
class LockedSingleton {
    static LockedSingleton* instance_;
    static std::mutex       mtx_;
    int callCount_ = 0;
    LockedSingleton() { std::cout << "[Locked] constructed\n"; }
public:
    static LockedSingleton* getInstance() {
        std::lock_guard<std::mutex> lk(mtx_);
        if (!instance_) instance_ = new LockedSingleton();
        return instance_;
    }
    void touch() { ++callCount_; }
};
LockedSingleton* LockedSingleton::instance_ = nullptr;
std::mutex       LockedSingleton::mtx_{};

// ---------- 3. Meyers' singleton — USE THIS ONE ----------
class Logger {
    int messageCount_ = 0;
    Logger() { std::cout << "[Meyers] constructed\n"; }
public:
    Logger(const Logger&)            = delete;
    Logger& operator=(const Logger&) = delete;

    static Logger& getInstance() {
        static Logger instance;     // C++11: thread-safe, lazy
        return instance;
    }

    void log(const std::string& msg) {
        ++messageCount_;
        std::cout << "[log " << messageCount_ << "] " << msg << '\n';
    }
};

int main() {
    // ---- demonstrate identity ----
    Logger& a = Logger::getInstance();
    Logger& b = Logger::getInstance();
    std::cout << "Same Meyers' instance? "
              << std::boolalpha << (&a == &b) << "\n\n";

    a.log("user logged in");
    b.log("user paid");

    // ---- demonstrate thread safety of Meyers' ----
    std::cout << "\n-- 8 threads hammering Logger::getInstance() --\n";
    std::vector<std::thread> threads;
    for (int i = 0; i < 8; ++i) {
        threads.emplace_back([i] {
            Logger::getInstance().log("from thread " + std::to_string(i));
        });
    }
    for (auto& t : threads) t.join();

    // ---- show the locked variant works too ----
    std::cout << "\n-- Locked singleton --\n";
    LockedSingleton::getInstance()->touch();
    LockedSingleton::getInstance()->touch();
    std::cout << "(no double construction)\n";
}
