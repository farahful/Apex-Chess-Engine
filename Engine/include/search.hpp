#pragma once

#include "board.hpp"
#include "move.hpp"
#include <cstdint>

namespace apex {

inline constexpr int MateScore = 30000;
inline constexpr int Infinity = 50000;

struct SearchResult {
    Move bestMove{};
    int score = 0;
    std::uint64_t nodes = 0;
};

// runs negamax to a given depth then returns the best move + score
SearchResult findBestMove(Board& board, int depth);

}