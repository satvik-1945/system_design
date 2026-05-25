#include "game.h"
#include "pieces.h"
#include <iostream>

Game::Game(std::unique_ptr<Player> white, std::unique_ptr<Player> black)
    : players_{std::move(white), std::move(black)} {
    board_.setupStandard();
}

bool Game::playTurn() {
    if (status_ != Status::InProgress) return false;
    Player& p = *players_[turn_];

    Move m = p.nextMove(board_);

    Piece* src = board_.at(m.from);
    if (!src || src->color() != p.color()) {
        std::cout << "  invalid: no own piece at source\n";
        return true;     // same player retries; in v1 we just continue
    }

    // Capture detection (for declaring win on king capture, since we skip check/checkmate logic)
    Piece* tgt = board_.at(m.to);
    bool isKingCapture = tgt != nullptr && dynamic_cast<King*>(tgt) != nullptr;

    if (!board_.move(m.from, m.to)) {
        std::cout << "  illegal move by " << p.name() << '\n';
        return true;
    }

    std::cout << "  " << p.name() << ": "
              << static_cast<char>('a' + m.from.col) << (m.from.row + 1)
              << " -> "
              << static_cast<char>('a' + m.to.col)   << (m.to.row + 1)
              << '\n';

    if (isKingCapture) {
        status_ = (p.color() == Color::White) ? Status::WhiteWins : Status::BlackWins;
        return false;
    }
    turn_ = 1 - turn_;
    return true;
}

const char* statusName(Status s) {
    switch (s) {
        case Status::InProgress: return "in progress";
        case Status::WhiteWins:  return "White wins";
        case Status::BlackWins:  return "Black wins";
        case Status::Draw:       return "draw";
    }
    return "?";
}
