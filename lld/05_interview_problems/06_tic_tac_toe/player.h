#pragma once
#include "board.h"
#include <string>

struct Move { int row; int col; };

class Player {
public:
    Player(std::string name, Mark mark) : name_(std::move(name)), mark_(mark) {}
    virtual ~Player() = default;

    const std::string& name() const { return name_; }
    Mark               mark() const { return mark_; }

    virtual Move nextMove(const Board& b) = 0;

protected:
    std::string name_;
    Mark        mark_;
};

// A scripted human player — moves are pre-fed, so we can run the demo without input.
class ScriptedPlayer : public Player {
public:
    ScriptedPlayer(std::string name, Mark mark, std::vector<Move> script)
        : Player(std::move(name), mark), script_(std::move(script)) {}
    Move nextMove(const Board&) override;
private:
    std::vector<Move> script_;
    size_t            i_ = 0;
};

class RandomComputerPlayer : public Player {
public:
    using Player::Player;
    Move nextMove(const Board& b) override;
};
