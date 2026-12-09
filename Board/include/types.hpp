#pragma once

#include <cstdint>
#include <string>

namespace apex {

using Square = std::uint8_t;
inline constexpr Square NoSquare = 64;

inline constexpr int rankOf(Square sq) {
    return sq / 8;
}
inline constexpr int fileOf(Square sq) {
    return sq % 8;
}
inline constexpr Square makeSquare(int rank, int file) {
    return static_cast<Square>(rank * 8 + file);
}
inline constexpr bool isOnBoard(int rank, int file) {
    return rank >= 0 && rank < 8 && file >= 0 && file < 8;
}

enum class Color : std::uint8_t {
    White = 0,
    Black,
    None,
};
inline constexpr Color opposite(Color c) {
    return c == Color::White ? Color::Black : Color::White;
}

enum class PieceType : std::uint8_t {
    None = 0,
    Pawn,
    Knight,
    Bishop,
    Rook,
    Queen,
    King,
};
struct Piece {
    PieceType type = PieceType::None;
    Color color = Color::None;

    constexpr bool isEmpty() const {
        return type == PieceType::None;
    }
    constexpr bool operator==(const Piece& other) const {
        return type == other.type && color == other.color;
    }


};

enum Castling : std::uint8_t {
        NoCastling = 0,
        WhiteKingSide = 1 << 0,
        WhiteQueenSide = 1 << 1,
        BlackKingSide = 1 << 2,
        BlackQueenSide = 1 << 3,
        AllCastling = WhiteKingSide | WhiteQueenSide | BlackKingSide | BlackQueenSide,
};

}
