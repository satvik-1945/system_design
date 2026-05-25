#pragma once
#include <string>

struct User {
    std::string id;
    std::string name;
    std::string email;
};

inline bool operator<(const User& a, const User& b)  { return a.id <  b.id; }
inline bool operator==(const User& a, const User& b) { return a.id == b.id; }
