#pragma once

struct Position {
    int row;        // 0..7  (0 = white's first rank)
    int col;        // 0..7  (0 = a-file)

    bool isOnBoard() const { return row >= 0 && row < 8 && col >= 0 && col < 8; }
    bool operator==(const Position& o) const { return row == o.row && col == o.col; }
};
