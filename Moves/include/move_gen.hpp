#pragma once

#include "board.hpp"
#include "move.hpp"
#include <vector>

namespace apex {

std::vector<Move> generatePseudoLegalMoves(const Board& board);
std::vector<Move> generateLegalMoves(Board& board);

}
