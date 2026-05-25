#pragma once

enum class Mark { Empty, X, O };

inline char markChar(Mark m) {
    switch (m) {
        case Mark::X: return 'X';
        case Mark::O: return 'O';
        default:      return '.';
    }
}

inline Mark opposite(Mark m) { return m == Mark::X ? Mark::O : Mark::X; }
