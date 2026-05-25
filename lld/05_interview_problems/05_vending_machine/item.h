#pragma once
#include <string>

struct Item {
    std::string code;       // e.g. "A1"
    std::string name;       // human-readable
    int         price;      // in cents (or smallest currency unit)
};
