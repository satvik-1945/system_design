#pragma once
#include "color.h"
#include "position.h"

class Board;

class Piece {
public:
    Piece(Color c) : color_(c) {}
    virtual ~Piece() = default;

    Color       color()    const { return color_; }
    bool        hasMoved() const { return hasMoved_; }
    void        setMoved()       { hasMoved_ = true; }

    virtual char        symbol()       const = 0;
    virtual bool        canMove(const Board& b, Position from, Position to) const = 0;

protected:
    Color color_;
    bool  hasMoved_ = false;
};
