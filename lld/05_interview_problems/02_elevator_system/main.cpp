#include "building.h"
#include <iostream>

int main() {
    Building b(/*floors*/10, /*elevators*/2, std::make_unique<NearestStrategy>());

    std::cout << "Tick 0 (initial)\n"; b.tick();

    std::cout << "\n--- passenger on floor 4 wants to go up ---\n";
    b.callElevator(4, Direction::Up);

    for (int t = 1; t <= 6; ++t) {
        std::cout << "Tick " << t << ":\n";
        b.tick();
    }

    std::cout << "\n--- passenger inside E0 picks floor 7 ---\n";
    b.selectFloor(0, 7);

    std::cout << "\n--- passenger on floor 2 wants to go up ---\n";
    b.callElevator(2, Direction::Up);

    for (int t = 7; t <= 14; ++t) {
        std::cout << "Tick " << t << ":\n";
        b.tick();
    }
}
