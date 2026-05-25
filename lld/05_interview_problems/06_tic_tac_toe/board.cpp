#include "board.h"
#include <iostream>

Board::Board(int size) : n_(size), grid_(size, std::vector<Mark>(size, Mark::Empty)) {}

bool Board::place(int r, int c, Mark m) {
    if (r < 0 || r >= n_ || c < 0 || c >= n_) return false;
    if (grid_[r][c] != Mark::Empty)            return false;
    grid_[r][c] = m;
    return true;
}

static Mark allSame(const std::vector<Mark>& v) {
    if (v.empty()) return Mark::Empty;
    Mark first = v.front();
    if (first == Mark::Empty) return Mark::Empty;
    for (Mark m : v) if (m != first) return Mark::Empty;
    return first;
}

Mark Board::winner() const {
    for (int i = 0; i < n_; ++i) {
        std::vector<Mark> row, col;
        for (int j = 0; j < n_; ++j) { row.push_back(grid_[i][j]); col.push_back(grid_[j][i]); }
        if (Mark w = allSame(row); w != Mark::Empty) return w;
        if (Mark w = allSame(col); w != Mark::Empty) return w;
    }
    std::vector<Mark> d1, d2;
    for (int i = 0; i < n_; ++i) {
        d1.push_back(grid_[i][i]);
        d2.push_back(grid_[i][n_ - 1 - i]);
    }
    if (Mark w = allSame(d1); w != Mark::Empty) return w;
    if (Mark w = allSame(d2); w != Mark::Empty) return w;
    return Mark::Empty;
}

bool Board::isFull() const {
    for (int i = 0; i < n_; ++i)
        for (int j = 0; j < n_; ++j)
            if (grid_[i][j] == Mark::Empty) return false;
    return true;
}

std::vector<std::pair<int,int>> Board::emptyCells() const {
    std::vector<std::pair<int,int>> out;
    for (int i = 0; i < n_; ++i)
        for (int j = 0; j < n_; ++j)
            if (grid_[i][j] == Mark::Empty) out.push_back({i, j});
    return out;
}

void Board::print() const {
    for (int i = 0; i < n_; ++i) {
        std::cout << "  ";
        for (int j = 0; j < n_; ++j) std::cout << markChar(grid_[i][j]) << ' ';
        std::cout << '\n';
    }
}
