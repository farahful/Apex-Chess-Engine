#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace Type {

inline constexpr int boardDimension = 8;
inline constexpr size_t squareCount = 64;
inline constexpr size_t colorCount = 2;
inline constexpr size_t pieceTypeCount = 6;
inline constexpr size_t pieceCount = 12;

enum class Color : uint8_t {
    White = 0,
    Black = 1,
};

constexpr Color opposite(Color color) noexcept {
    return color == Color::White ? Color::Black : Color::White;
}

enum class PieceType : uint8_t {
    Pawn = 0,
    Knight,
    Bishop,
    Rook,
    Queen,
    King,
};

enum class Piece : uint8_t {
    WhitePawn = 0,
    WhiteKnight,
    WhiteBishop,
    WhiteRook,
    WhiteQueen,
    WhiteKing,
    BlackPawn,
    BlackKnight,
    BlackBishop,
    BlackRook,
    BlackQueen,
    BlackKing,
    None = 12, // empty
};


constexpr size_t pieceIndex(Piece piece) noexcept {
    return static_cast<size_t>(piece);
}

// piece index = color * 6 + type
constexpr Piece makePiece(Color color, PieceType type) noexcept {
    const auto colorOffset = static_cast<uint8_t>(color) * pieceTypeCount;
    return static_cast<Piece>(colorOffset + static_cast<uint8_t>(type));
}

constexpr Color colorOf(Piece piece) noexcept {
    return pieceIndex(piece) < pieceTypeCount ? Color::White : Color::Black;
}

constexpr PieceType typeOf(Piece piece) noexcept {
    return static_cast<PieceType>(pieceIndex(piece) % pieceTypeCount);
}

constexpr char pieceToChar(Piece piece) noexcept {
    constexpr std::array<char, pieceCount + 1> symbols = {
        'P', 'N', 'B', 'R', 'Q', 'K', 'p', 'n', 'b', 'r', 'q', 'k', '.',
    };
    return symbols[pieceIndex(piece)];
}

constexpr Piece charToPiece(char symbol) noexcept {
    switch (symbol) {
        case 'P': return Piece::WhitePawn;
        case 'N': return Piece::WhiteKnight;
        case 'B': return Piece::WhiteBishop;
        case 'R': return Piece::WhiteRook;
        case 'Q': return Piece::WhiteQueen;
        case 'K': return Piece::WhiteKing;
        case 'p': return Piece::BlackPawn;
        case 'n': return Piece::BlackKnight;
        case 'b': return Piece::BlackBishop;
        case 'r': return Piece::BlackRook;
        case 'q': return Piece::BlackQueen;
        case 'k': return Piece::BlackKing;
        default:  return Piece::None;
    }
}

enum class Square : uint8_t {
    A1 = 0, B1, C1, D1, E1, F1, G1, H1,
    A2,     B2, C2, D2, E2, F2, G2, H2,
    A3,     B3, C3, D3, E3, F3, G3, H3,
    A4,     B4, C4, D4, E4, F4, G4, H4,
    A5,     B5, C5, D5, E5, F5, G5, H5,
    A6,     B6, C6, D6, E6, F6, G6, H6,
    A7,     B7, C7, D7, E7, F7, G7, H7,
    A8,     B8, C8, D8, E8, F8, G8, H8,
    None = 64,
};

constexpr int squareIndex(Square square) noexcept {
    return static_cast<int>(square);
}

constexpr int fileOf(Square square) noexcept {
    return squareIndex(square) % boardDimension;
}

constexpr int rankOf(Square square) noexcept {
    return squareIndex(square) / boardDimension;
}

constexpr Square makeSquare(int file, int rank) noexcept {
    return static_cast<Square>(rank * boardDimension + file);
}

inline std::optional<Square> parseSquare(std::string_view square) noexcept {
    if (square.size() != 2) {
        return std::nullopt;
    }

    const char fileChar = square[0];
    const char rankChar = square[1];
    const bool validFile = fileChar >= 'a' && fileChar <= 'h';
    const bool validRank = rankChar >= '1' && rankChar <= '8';
    if (!validFile || !validRank) {
        return std::nullopt;
    }

    return makeSquare(fileChar - 'a', rankChar - '1');
}

inline std::string squareToString(Square square) {
    if (square == Square::None) {
        return "-";
    }

    const char fileChar = static_cast<char>('a' + fileOf(square));
    const char rankChar = static_cast<char>('1' + rankOf(square));
    return {fileChar, rankChar};
}

using CastlingRights = uint8_t;

inline constexpr CastlingRights noCastling = 0;
inline constexpr CastlingRights whiteKingSide = 1U << 0;
inline constexpr CastlingRights whiteQueenSide = 1U << 1;
inline constexpr CastlingRights blackKingSide = 1U << 2;
inline constexpr CastlingRights blackQueenSide = 1U << 3;
inline constexpr CastlingRights allCastling = whiteKingSide | whiteQueenSide
                                            | blackKingSide | blackQueenSide;

}
