#pragma once

#include "board.hpp"
#include "move.hpp"
#include <cstdint>
#include <vector>

namespace apex {

enum class GameStatus : std::uint8_t {
    Ongoing = 0,
    Checkmate,
    Stalemate,
    DrawFiftyMove,
    DrawInsufficientMaterial,
};

bool isInsufficientMaterial(const Board& board);
GameStatus getGameStatus(const Board& board, const std::vector<Move>& legalMoves);

}