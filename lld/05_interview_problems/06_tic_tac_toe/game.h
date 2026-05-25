#pragma once
#include "board.h"
#include "player.h"
#include <array>
#include <memory>

enum class GameStatus { InProgress, XWins, OWins, Draw };

class Game {
public:
    Game(int boardSize,
         std::unique_ptr<Player> playerX,
         std::unique_ptr<Player> playerO);

    bool        playTurn();      // returns true if game continues
    GameStatus  status() const   { return status_; }
    const Board& board() const   { return board_; }

private:
    Board                                     board_;
    std::array<std::unique_ptr<Player>, 2>    players_;
    int                                       turn_ = 0;
    GameStatus                                status_ = GameStatus::InProgress;
};

const char* gameStatusName(GameStatus s);
