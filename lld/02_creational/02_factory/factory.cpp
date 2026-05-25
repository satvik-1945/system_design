// Factory Method — three variants side by side.
//
// Build:  g++ -std=c++17 -O2 -Wall factory.cpp -o factory && ./factory

#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>

// ---------- Product hierarchy ----------
class Notification {
public:
    virtual ~Notification() = default;
    virtual void send(const std::string& msg) const = 0;
};

class EmailNotification : public Notification {
public:
    void send(const std::string& m) const override {
        std::cout << "[Email] " << m << '\n';
    }
};

class SmsNotification : public Notification {
public:
    void send(const std::string& m) const override {
        std::cout << "[SMS] "   << m << '\n';
    }
};

class PushNotification : public Notification {
public:
    void send(const std::string& m) const override {
        std::cout << "[Push] "  << m << '\n';
    }
};

// ---------- 1. Simple Factory ----------
class SimpleNotificationFactory {
public:
    static std::unique_ptr<Notification> create(const std::string& channel) {
        if (channel == "email") return std::make_unique<EmailNotification>();
        if (channel == "sms")   return std::make_unique<SmsNotification>();
        if (channel == "push")  return std::make_unique<PushNotification>();
        throw std::invalid_argument("unknown channel: " + channel);
    }
};

// ---------- 2. GoF Factory Method ----------
class NotificationDispatcher {
public:
    virtual ~NotificationDispatcher() = default;
    void dispatch(const std::string& msg) const {
        auto n = createNotification();
        n->send(msg);
    }
protected:
    virtual std::unique_ptr<Notification> createNotification() const = 0;
};

class EmailDispatcher : public NotificationDispatcher {
protected:
    std::unique_ptr<Notification> createNotification() const override {
        return std::make_unique<EmailNotification>();
    }
};

class SmsDispatcher : public NotificationDispatcher {
protected:
    std::unique_ptr<Notification> createNotification() const override {
        return std::make_unique<SmsNotification>();
    }
};

// ---------- 3. Registered Factory (open for extension) ----------
class RegistryFactory {
    using Creator = std::function<std::unique_ptr<Notification>()>;
    std::map<std::string, Creator> creators_;
public:
    void registerType(const std::string& key, Creator c) {
        creators_[key] = std::move(c);
    }
    std::unique_ptr<Notification> create(const std::string& key) const {
        auto it = creators_.find(key);
        if (it == creators_.end())
            throw std::invalid_argument("unknown channel: " + key);
        return it->second();
    }
};

int main() {
    std::cout << "-- Simple Factory --\n";
    SimpleNotificationFactory::create("email")->send("verify your email");
    SimpleNotificationFactory::create("sms")  ->send("OTP: 123456");

    std::cout << "\n-- Factory Method (subclass decides) --\n";
    EmailDispatcher ed;
    SmsDispatcher   sd;
    ed.dispatch("welcome!");
    sd.dispatch("your order shipped");

    std::cout << "\n-- Registered Factory (no edits to add a type) --\n";
    RegistryFactory reg;
    reg.registerType("email", [] { return std::make_unique<EmailNotification>(); });
    reg.registerType("push",  [] { return std::make_unique<PushNotification>(); });
    // a 3rd-party module could later add "whatsapp" without touching this file:
    reg.registerType("whatsapp", [] {
        struct WhatsAppNotification : Notification {
            void send(const std::string& m) const override {
                std::cout << "[WhatsApp] " << m << '\n';
            }
        };
        return std::make_unique<WhatsAppNotification>();
    });
    reg.create("email")   ->send("hello via email");
    reg.create("push")    ->send("hello via push");
    reg.create("whatsapp")->send("hello via whatsapp");
}
