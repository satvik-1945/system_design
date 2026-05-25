#include "application.h"
#include <iostream>

int main() {
    Application app;
    app.addUser({"u1", "Alice",   "a@x"});
    app.addUser({"u2", "Bob",     "b@x"});
    app.addUser({"u3", "Charlie", "c@x"});

    EqualSplit   eq;
    ExactSplit   exact;
    PercentSplit pct;

    std::cout << "-- Alice pays $300 dinner, split equally among 3 --\n";
    app.addExpense("u1", 300.0, {"u1","u2","u3"}, {}, eq, "dinner");

    std::cout << "\n-- Bob pays $90 cab, exact split (Alice 50, Bob 30, Charlie 10) --\n";
    app.addExpense("u2", 90.0, {"u1","u2","u3"}, {50,30,10}, exact, "cab");

    std::cout << "\n-- Charlie pays $200 hotel, split by percent (40/40/20) --\n";
    app.addExpense("u3", 200.0, {"u1","u2","u3"}, {40,40,20}, pct, "hotel");

    app.showAllBalances();

    std::cout << "\nNet per user:\n";
    app.showUserNet("u1");
    app.showUserNet("u2");
    app.showUserNet("u3");

    std::cout << "\nPairwise:\n";
    app.showPairwise("u1","u2");
    app.showPairwise("u1","u3");
    app.showPairwise("u2","u3");

    std::cout << '\n';
    app.showSimplified();
}
