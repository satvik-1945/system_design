#include "board.h"
#include "pieces.h"
#include <iostream>

Board::Board() = default;

Piece*       Board::at(Position p)       { return cells_[p.row][p.col].get(); }
const Piece* Board::at(Position p) const { return cells_[p.row][p.col].get(); }

void Board::place(Position p, std::unique_ptr<Piece> piece) {
    cells_[p.row][p.col] = std::move(piece);
}

bool Board::move(Position from, Position to) {
    Piece* p = at(from);
    if (!p) return false;
    if (!p->canMove(*this, from, to)) return false;
    cells_[to.row][to.col] = std::move(cells_[from.row][from.col]);
    cells_[to.row][to.col]->setMoved();
    return true;
}

bool Board::isPathClear(Position from, Position to) const {
    int dr = to.row - from.row;
    int dc = to.col - from.col;
    int sr = (dr > 0) - (dr < 0);
    int sc = (dc > 0) - (dc < 0);
    Position cur{from.row + sr, from.col + sc};
    while (!(cur == to)) {
        if (cells_[cur.row][cur.col]) return false;
        cur.row += sr;
        cur.col += sc;
    }
    return true;
}

void Board::print() const {
    std::cout << "    a b c d e f g h\n";
    for (int r = 7; r >= 0; --r) {
        std::cout << "  " << (r + 1) << ' ';
        for (int c = 0; c < 8; ++c) {
            const Piece* p = cells_[r][c].get();
            std::cout << (p ? p->symbol() : '.') << ' ';
        }
        std::cout << '\n';
    }
}

void Board::setupStandard() {
    for (int c = 0; c < 8; ++c) {
        place({1, c}, std::make_unique<Pawn>(Color::White));
        place({6, c}, std::make_unique<Pawn>(Color::Black));
    }
    auto majorRow = [&](int r, Color color) {
        place({r, 0}, std::make_unique<Rook>(color));
        place({r, 1}, std::make_unique<Knight>(color));
        place({r, 2}, std::make_unique<Bishop>(color));
        place({r, 3}, std::make_unique<Queen>(color));
        place({r, 4}, std::make_unique<King>(color));
        place({r, 5}, std::make_unique<Bishop>(color));
        place({r, 6}, std::make_unique<Knight>(color));
        place({r, 7}, std::make_unique<Rook>(color));
    };
    majorRow(0, Color::White);
    majorRow(7, Color::Black);
}
