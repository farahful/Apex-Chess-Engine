#pragma once

#include "types.hpp"
#include <array>
#include <string>
#include <string_view>

namespace apex {

inline constexpr std::string_view startFEN =
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

class Board {
public:
    Board();

    void clear();
    void loadFEN(std::string_view fen);
    void reset() {
        loadFEN(startFEN);
    }

    Piece at(Square sq) const { return squares_[sq]; }
    void setPiece(Square sq, Piece p);
    void clearSquare(Square sq);

    Color sideToMove() const { return sideToMove_; }
    std::uint8_t castlingRights() const { return castling_; }
    Square enPassantSquare() const { return enPassant_; }

    int halfmoveClock() const { return halfmoveClock_; }
    int fullmoveNumber() const { return fullmoveNumber_; }
    Square kingSquare(Color c) const {
        return kingSquare_[static_cast<int>(c)];
    }

    void setSideToMove(Color c) { sideToMove_ = c; }
    void setCastlingRights(std::uint8_t rights) { castling_ = rights; }
    void setEnPassantSquare(Square sq) { enPassant_ = sq; }
    void setHalfmoveClock(int clock) { halfmoveClock_ = clock; }
    void setFullmoveNumber(int num) { fullmoveNumber_ = num; }

    std::string toString() const;

private:
    std::array<Piece, 64> squares_{};
    Color sideToMove_ = Color::White;
    std::uint8_t castling_ = NoCastling;
    Square enPassant_ = NoSquare;
    int halfmoveClock_ = 0;
    int fullmoveNumber_ = 1;
    std::array<Square, 2> kingSquare_{NoSquare, NoSquare};
};

}
