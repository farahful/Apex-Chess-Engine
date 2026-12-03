#pragma once

#include "apex/Type.h"

#include <bit>
#include <cstdint>

namespace apex {

using Bitboard = uint64_t;

inline constexpr Bitboard emptyBitboard = 0ULL;

constexpr Bitboard squareMask(Type::Square square) noexcept {
    return 1ULL << Type::squareIndex(square);
}

constexpr bool containsSquare(Bitboard board, Type::Square square) noexcept {
    return (board & squareMask(square)) != 0;
}

constexpr Bitboard withSquare(Bitboard board, Type::Square square) noexcept {
    return board | squareMask(square);
}

constexpr Bitboard withoutSquare(Bitboard board, Type::Square square) noexcept {
    return board & ~squareMask(square);
}

constexpr int countPieces(Bitboard board) noexcept {
    return std::popcount(board);
}

}