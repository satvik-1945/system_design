#include "player.h"
#include <stdexcept>

Move ScriptedPlayer::nextMove(const Board&) {
    if (i_ >= moves_.size()) throw std::runtime_error("script exhausted");
    return moves_[i_++];
}
