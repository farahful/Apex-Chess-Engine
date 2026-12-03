#pragma once

#include "apex/Bitboard.h"
#include "apex/Type.h"

#include <array>
#include <string>

namespace apex {

class Position {
public:
    static Position empty() noexcept;
    static Position startingPosition() noexcept;

    Type::Piece pieceAt(Type::Square square) const noexcept;
    Bitboard pieces(Type::Piece piece) const noexcept;
    Bitboard occupancy(Type::Color color) const noexcept;
    Bitboard occupied() const noexcept;
    Bitboard emptySquares() const noexcept;

    Type::Color sideToMove() const noexcept;
    Type::CastlingRights castlingRights() const noexcept;
    Type::Square enPassantSquare() const noexcept;
    int halfmoveClock() const noexcept;
    int fullmoveNumber() const noexcept;

    bool hasValidInvariants() const noexcept;
    std::string toBoardString() const;

    void placePiece(Type::Piece piece, Type::Square square) noexcept;
    void removePiece(Type::Square square) noexcept;
    void setSideToMove(Type::Color color) noexcept;
    void setCastlingRights(Type::CastlingRights rights) noexcept;
    void setEnPassantSquare(Type::Square square) noexcept;
    void setHalfmoveClock(int count) noexcept;
    void setFullmoveNumber(int number) noexcept;

private:
    void placeBackRank(Type::Color color, int rank) noexcept;
    void placePawnRank(Type::Color color, int rank) noexcept;

    bool hasDisjointPieceBitboards() const noexcept;
    bool hasOneKingPerSide() const noexcept;
    std::string formatRank(int rank) const;

    std::array<Bitboard, Type::pieceCount> pieceBitboards{};
    Type::Color activeColor = Type::Color::White;
    Type::CastlingRights castling = Type::noCastling;
    Type::Square enPassant = Type::Square::None;
    int halfmoves = 0;
    int fullmoves = 1;
};

}