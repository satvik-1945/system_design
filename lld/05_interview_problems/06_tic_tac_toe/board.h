#pragma once
#include "mark.h"
#include <vector>

class Board {
public:
    explicit Board(int size = 3);

    int  size() const { return n_; }
    Mark at(int r, int c) const { return grid_[r][c]; }
    bool place(int r, int c, Mark m);     // false if invalid

    // Returns Mark::X or Mark::O if there's a winner; otherwise Mark::Empty.
    Mark winner() const;
    bool isFull() const;
    std::vector<std::pair<int,int>> emptyCells() const;
    void print() const;

private:
    int n_;
    std::vector<std::vector<Mark>> grid_;
};
