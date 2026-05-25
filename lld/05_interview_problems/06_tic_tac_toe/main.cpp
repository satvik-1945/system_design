#include "game.h"
#include <iostream>

int main() {
    // X plays a winning diagonal.
    std::vector<Move> xMoves = {{0,0}, {1,1}, {2,2}};
    std::vector<Move> oMoves = {{0,1}, {0,2}};

    Game g(/*size*/3,
           std::make_unique<ScriptedPlayer>("X", Mark::X, xMoves),
           std::make_unique<ScriptedPlayer>("O", Mark::O, oMoves));

    while (g.playTurn()) {
        g.board().print();
        std::cout << "  ---\n";
    }
    g.board().print();
    std::cout << "  result: " << gameStatusName(g.status()) << '\n';

    std::cout << "\n-- random vs random (4x4) --\n";
    Game g2(4,
            std::make_unique<RandomComputerPlayer>("X", Mark::X),
            std::make_unique<RandomComputerPlayer>("O", Mark::O));
    while (g2.playTurn()) {}
    g2.board().print();
    std::cout << "  result: " << gameStatusName(g2.status()) << '\n';
}
