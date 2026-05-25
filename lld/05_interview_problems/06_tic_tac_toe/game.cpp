#include "game.h"
#include <iostream>

Game::Game(int boardSize, std::unique_ptr<Player> playerX, std::unique_ptr<Player> playerO)
    : board_(boardSize), players_{std::move(playerX), std::move(playerO)} {}

bool Game::playTurn() {
    if (status_ != GameStatus::InProgress) return false;
    Player& p = *players_[turn_];

    Move m = p.nextMove(board_);
    if (!board_.place(m.row, m.col, p.mark())) {
        std::cout << "  invalid move by " << p.name() << " (" << m.row << "," << m.col << ")\n";
        return true;     // ask again — same player's turn
    }
    std::cout << "  " << p.name() << " played (" << m.row << "," << m.col << ")\n";
    Mark w = board_.winner();
    if (w == Mark::X) status_ = GameStatus::XWins;
    else if (w == Mark::O) status_ = GameStatus::OWins;
    else if (board_.isFull()) status_ = GameStatus::Draw;
    else turn_ = 1 - turn_;
    return status_ == GameStatus::InProgress;
}

const char* gameStatusName(GameStatus s) {
    switch (s) {
        case GameStatus::InProgress: return "in progress";
        case GameStatus::XWins:      return "X wins";
        case GameStatus::OWins:      return "O wins";
        case GameStatus::Draw:       return "draw";
    }
    return "?";
}
