// Mediator — chat room.
//
// Build:  g++ -std=c++17 -O2 -Wall mediator.cpp -o mediator && ./mediator

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

class User;

class ChatRoom {
    std::vector<User*> users_;
public:
    void enter(User* u)  { users_.push_back(u); }
    void leave(User* u)  { users_.erase(std::remove(users_.begin(), users_.end(), u), users_.end()); }
    void post(User* from, const std::string& msg);
};

class User {
    std::string name_;
    ChatRoom&   room_;
public:
    User(std::string name, ChatRoom& room) : name_(std::move(name)), room_(room) {
        room_.enter(this);
    }
    ~User() { room_.leave(this); }

    const std::string& name() const { return name_; }
    void send(const std::string& msg) { room_.post(this, msg); }
    void receive(const std::string& from, const std::string& msg) {
        std::cout << "  [" << name_ << "] from " << from << ": " << msg << '\n';
    }
};

void ChatRoom::post(User* from, const std::string& msg) {
    for (auto* u : users_) if (u != from) u->receive(from->name(), msg);
}

int main() {
    ChatRoom room;
    User a("Alice", room);
    User b("Bob",   room);
    User c("Charlie", room);

    a.send("hi everyone");
    b.send("hey Alice");
    c.send("good morning");
}
