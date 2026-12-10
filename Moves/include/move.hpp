#pragma once

#include "board.hpp"

namespace apex {

enum class MoveFlag : std::uint8_t {
    Normal = 0,
    DoublePawnPush,
    EnPassant,
    CastleKingSide,
    CastleQueenSide,
    Promotion,
};

struct Move {
    Square from = NoSquare;
    Square to = NoSquare;
    PieceType promotion = PieceType::None;
    MoveFlag flag = MoveFlag::Normal;

    constexpr bool isNull() const {
        return from == NoSquare || to == NoSquare;
    }
    constexpr bool operator==(const Move& other) const {
        return from == other.from && to == other.to &&
            promotion == other.promotion && flag == other.flag;
    }
};

struct UndoState {
    Piece captured{};
    std::uint8_t prevCastling = NoCastling;
    Square prevEnPassant = NoSquare;
    int prevHalfmoveClock = 0;
};

UndoState makeMove(Board& board, const Move& move);
void unmakeMove(Board& board, const Move& move, const UndoState& undo);

}