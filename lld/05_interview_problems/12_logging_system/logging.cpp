// Logging System — single-file demo.
//
// Build:  g++ -std=c++17 -O2 -Wall logging.cpp -o logging -pthread && ./logging

#include <chrono>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <vector>

enum class Level { DEBUG, INFO, WARN, ERROR, FATAL };
static const char* levelName(Level l) {
    switch (l) {
        case Level::DEBUG: return "DEBUG";
        case Level::INFO:  return "INFO";
        case Level::WARN:  return "WARN";
        case Level::ERROR: return "ERROR";
        case Level::FATAL: return "FATAL";
    }
    return "?";
}

struct LogRecord {
    std::chrono::system_clock::time_point ts;
    Level level;
    std::string loggerName;
    std::string message;
};

class Formatter {
public:
    virtual ~Formatter() = default;
    virtual std::string format(const LogRecord&) const = 0;
};
class SimpleFormatter : public Formatter {
public:
    std::string format(const LogRecord& r) const override {
        auto t = std::chrono::system_clock::to_time_t(r.ts);
        std::ostringstream out;
        out << std::put_time(std::localtime(&t), "%H:%M:%S") << ' '
            << '[' << levelName(r.level) << "] "
            << r.loggerName << ": " << r.message;
        return out.str();
    }
};

class Sink {
public:
    virtual ~Sink() = default;
    virtual void write(const std::string& formatted) = 0;
};
class ConsoleSink : public Sink {
    std::mutex mu_;
public:
    void write(const std::string& s) override {
        std::lock_guard<std::mutex> lk(mu_);
        std::cout << s << '\n';
    }
};
class FileSink : public Sink {
    std::ofstream out_;
    std::mutex mu_;
public:
    explicit FileSink(const std::string& path) : out_(path, std::ios::app) {}
    void write(const std::string& s) override {
        std::lock_guard<std::mutex> lk(mu_);
        out_ << s << '\n';
    }
};

class Logger {
    std::string                          name_;
    Level                                threshold_ = Level::INFO;
    std::vector<std::shared_ptr<Sink>>   sinks_;
    std::shared_ptr<Formatter>           formatter_;
    std::mutex                           mu_;

public:
    explicit Logger(std::string name)
        : name_(std::move(name)), formatter_(std::make_shared<SimpleFormatter>()) {}

    void setThreshold(Level l) { threshold_ = l; }
    void addSink(std::shared_ptr<Sink> s) { sinks_.push_back(std::move(s)); }
    void setFormatter(std::shared_ptr<Formatter> f) { formatter_ = std::move(f); }

    void log(Level l, const std::string& msg) {
        if (static_cast<int>(l) < static_cast<int>(threshold_)) return;
        LogRecord r{std::chrono::system_clock::now(), l, name_, msg};
        std::string formatted = formatter_->format(r);
        std::lock_guard<std::mutex> lk(mu_);
        for (auto& s : sinks_) s->write(formatted);
    }
    void debug(const std::string& m) { log(Level::DEBUG, m); }
    void info (const std::string& m) { log(Level::INFO,  m); }
    void warn (const std::string& m) { log(Level::WARN,  m); }
    void error(const std::string& m) { log(Level::ERROR, m); }
};

class LoggerFactory {
    std::map<std::string, std::shared_ptr<Logger>> loggers_;
    std::mutex mu_;
    LoggerFactory() = default;
public:
    static LoggerFactory& instance() {
        static LoggerFactory f;
        return f;
    }
    std::shared_ptr<Logger> get(const std::string& name) {
        std::lock_guard<std::mutex> lk(mu_);
        auto it = loggers_.find(name);
        if (it != loggers_.end()) return it->second;
        auto l = std::make_shared<Logger>(name);
        loggers_[name] = l;
        return l;
    }
};

int main() {
    auto& fac = LoggerFactory::instance();
    auto cons = std::make_shared<ConsoleSink>();

    auto root  = fac.get("root");
    root->addSink(cons);

    auto api   = fac.get("api");
    api->addSink(cons);
    api->setThreshold(Level::DEBUG);

    auto db    = fac.get("db");
    db->addSink(cons);
    db->setThreshold(Level::WARN);

    root->info("starting up");
    api->debug("authenticated user 42");
    api->info("GET /orders");
    db->info("query took 15ms");          // suppressed (below threshold)
    db->warn("slow query 2000ms");
    db->error("connection lost");
}
