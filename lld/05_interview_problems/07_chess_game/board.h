#pragma once
#include "piece.h"
#include <array>
#include <memory>

class Board {
public:
    Board();

    Piece*       at(Position p);
    const Piece* at(Position p) const;
    void         place(Position p, std::unique_ptr<Piece> piece);

    bool move(Position from, Position to);   // honours piece->canMove

    bool isPathClear(Position from, Position to) const;  // for sliding pieces

    void print() const;

    // Set up a standard initial chess position.
    void setupStandard();

private:
    std::array<std::array<std::unique_ptr<Piece>, 8>, 8> cells_;
};
