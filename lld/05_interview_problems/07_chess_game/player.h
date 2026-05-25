#pragma once
#include "board.h"
#include <string>
#include <vector>

struct Move { Position from; Position to; };

class Player {
public:
    Player(std::string name, Color color) : name_(std::move(name)), color_(color) {}
    virtual ~Player() = default;

    const std::string& name()  const { return name_; }
    Color              color() const { return color_; }

    virtual Move nextMove(const Board&) = 0;

protected:
    std::string name_;
    Color       color_;
};

class ScriptedPlayer : public Player {
public:
    ScriptedPlayer(std::string n, Color c, std::vector<Move> moves)
        : Player(std::move(n), c), moves_(std::move(moves)) {}
    Move nextMove(const Board&) override;
private:
    std::vector<Move> moves_;
    size_t            i_ = 0;
};
