#include "player.h"
#include <random>
#include <stdexcept>

Move ScriptedPlayer::nextMove(const Board&) {
    if (i_ >= script_.size()) throw std::runtime_error("script exhausted");
    return script_[i_++];
}

Move RandomComputerPlayer::nextMove(const Board& b) {
    auto cells = b.emptyCells();
    if (cells.empty()) throw std::runtime_error("no moves");
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<size_t> d(0, cells.size() - 1);
    auto [r, c] = cells[d(rng)];
    return {r, c};
}
