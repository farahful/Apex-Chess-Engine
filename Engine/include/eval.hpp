#pragma once

#include "board.hpp"

namespace apex {

int pieceValue(PieceType type);
int evaluate(const Board& board);

}