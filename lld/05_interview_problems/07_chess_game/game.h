#pragma once
#include "board.h"
#include "player.h"
#include <array>
#include <memory>

enum class Status { InProgress, WhiteWins, BlackWins, Draw };

class Game {
public:
    Game(std::unique_ptr<Player> white, std::unique_ptr<Player> black);

    bool   playTurn();      // returns true if game continues
    Status status() const { return status_; }
    Board& board()        { return board_; }

private:
    Board                                  board_;
    std::array<std::unique_ptr<Player>, 2> players_;
    int                                    turn_ = 0;       // 0 = white, 1 = black
    Status                                 status_ = Status::InProgress;
};

const char* statusName(Status s);
