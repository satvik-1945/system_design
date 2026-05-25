#include "pieces.h"
#include "board.h"
#include <cstdlib>

namespace {
    bool destinationIsOwn(const Board& b, Color self, Position to) {
        const Piece* dst = b.at(to);
        return dst != nullptr && dst->color() == self;
    }
}

// ---------- King ----------
bool King::canMove(const Board& b, Position from, Position to) const {
    if (!to.isOnBoard()) return false;
    if (destinationIsOwn(b, color_, to)) return false;
    int dr = std::abs(from.row - to.row);
    int dc = std::abs(from.col - to.col);
    return std::max(dr, dc) == 1;
}

// ---------- Queen ----------
bool Queen::canMove(const Board& b, Position from, Position to) const {
    if (!to.isOnBoard()) return false;
    if (destinationIsOwn(b, color_, to)) return false;
    int dr = from.row - to.row, dc = from.col - to.col;
    bool straight = (dr == 0) ^ (dc == 0);
    bool diagonal = (std::abs(dr) == std::abs(dc) && dr != 0);
    if (!(straight || diagonal)) return false;
    return b.isPathClear(from, to);
}

// ---------- Rook ----------
bool Rook::canMove(const Board& b, Position from, Position to) const {
    if (!to.isOnBoard()) return false;
    if (destinationIsOwn(b, color_, to)) return false;
    if (from.row != to.row && from.col != to.col) return false;
    if (from == to) return false;
    return b.isPathClear(from, to);
}

// ---------- Bishop ----------
bool Bishop::canMove(const Board& b, Position from, Position to) const {
    if (!to.isOnBoard()) return false;
    if (destinationIsOwn(b, color_, to)) return false;
    int dr = from.row - to.row, dc = from.col - to.col;
    if (std::abs(dr) != std::abs(dc) || dr == 0) return false;
    return b.isPathClear(from, to);
}

// ---------- Knight ----------
bool Knight::canMove(const Board& b, Position from, Position to) const {
    if (!to.isOnBoard()) return false;
    if (destinationIsOwn(b, color_, to)) return false;
    int dr = std::abs(from.row - to.row);
    int dc = std::abs(from.col - to.col);
    return (dr == 1 && dc == 2) || (dr == 2 && dc == 1);
}

// ---------- Pawn (basic; no en-passant, no promotion in v1) ----------
bool Pawn::canMove(const Board& b, Position from, Position to) const {
    if (!to.isOnBoard()) return false;
    if (destinationIsOwn(b, color_, to)) return false;

    int dir = (color_ == Color::White) ? +1 : -1;
    int dr  = to.row - from.row;
    int dc  = to.col - from.col;

    const Piece* dst = b.at(to);
    // 1-square forward, no capture
    if (dc == 0 && dr == dir && dst == nullptr) return true;
    // 2-square forward from start, no capture, path clear
    int startRow = (color_ == Color::White) ? 1 : 6;
    if (dc == 0 && dr == 2 * dir && from.row == startRow
        && dst == nullptr
        && b.at(Position{from.row + dir, from.col}) == nullptr) return true;
    // diagonal capture
    if (std::abs(dc) == 1 && dr == dir && dst != nullptr && dst->color() != color_) return true;
    return false;
}
