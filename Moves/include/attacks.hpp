#pragma once

#include "board.hpp"

namespace apex {

bool isSquareAttacked(const Board& board, Square sq, Color byColor);
bool isInCheck(const Board& board, Color side);

}
