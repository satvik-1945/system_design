#pragma once
#include "piece.h"

class King : public Piece { public:
    using Piece::Piece;
    char symbol() const override { return color_ == Color::White ? 'K' : 'k'; }
    bool canMove(const Board& b, Position from, Position to) const override;
};

class Queen : public Piece { public:
    using Piece::Piece;
    char symbol() const override { return color_ == Color::White ? 'Q' : 'q'; }
    bool canMove(const Board& b, Position from, Position to) const override;
};

class Rook : public Piece { public:
    using Piece::Piece;
    char symbol() const override { return color_ == Color::White ? 'R' : 'r'; }
    bool canMove(const Board& b, Position from, Position to) const override;
};

class Bishop : public Piece { public:
    using Piece::Piece;
    char symbol() const override { return color_ == Color::White ? 'B' : 'b'; }
    bool canMove(const Board& b, Position from, Position to) const override;
};

class Knight : public Piece { public:
    using Piece::Piece;
    char symbol() const override { return color_ == Color::White ? 'N' : 'n'; }
    bool canMove(const Board& b, Position from, Position to) const override;
};

class Pawn : public Piece { public:
    using Piece::Piece;
    char symbol() const override { return color_ == Color::White ? 'P' : 'p'; }
    bool canMove(const Board& b, Position from, Position to) const override;
};
