#include "game.h"
#include <iostream>

// Helper to write moves like "e2e4" for readability.
static Move sqMove(const std::string& s) {
    return Move{Position{s[1] - '1', s[0] - 'a'},
                Position{s[3] - '1', s[2] - 'a'}};
}

int main() {
    // Scholar's mate-ish demo (White wins by capturing the Black king,
    // since we don't model checkmate in v1).
    std::vector<Move> whiteMoves = {
        sqMove("e2e4"),    // 1. e4
        sqMove("f1c4"),    // 2. Bc4
        sqMove("d1f3"),    // 3. Qf3
        sqMove("f3f7"),    // 4. Qxf7  (captures the black f-pawn)
        sqMove("c4f7"),    // 5. Bxf7  (now bishop takes its place)
        sqMove("f7e8"),    // 6. Bxe8  (king capture in our simplified model)
    };
    std::vector<Move> blackMoves = {
        sqMove("e7e5"),    // 1...e5
        sqMove("b8c6"),    // 2...Nc6
        sqMove("g8f6"),    // 3...Nf6  (legal but doesn't defend f7)
        sqMove("f6e4"),    // 4...Nxe4 (does not actually exist mid-game; for demo flow)
        sqMove("e4d2"),    // 5...Nxd2
    };

    Game g(std::make_unique<ScriptedPlayer>("White", Color::White, whiteMoves),
           std::make_unique<ScriptedPlayer>("Black", Color::Black, blackMoves));

    g.board().print();
    std::cout << "  ---\n";
    while (g.playTurn()) {
        g.board().print();
        std::cout << "  ---\n";
    }
    g.board().print();
    std::cout << "  result: " << statusName(g.status()) << '\n';
}
