#include "move.hpp"
#include "attacks.hpp"

namespace apex {

namespace {
void stripCastlingForSquare(std::uint8_t& rights, Square sq) {
    switch (sq) {
        case 0:  rights &= ~WhiteQueenSide; break;                   // a1
        case 4:  rights &= ~(WhiteKingSide | WhiteQueenSide); break; // e1
        case 7:  rights &= ~WhiteKingSide; break;                    // h1
        case 56: rights &= ~BlackQueenSide; break;                   // a8
        case 60: rights &= ~(BlackKingSide | BlackQueenSide); break; // e8
        case 63: rights &= ~BlackKingSide; break;                    // h8
        default: break;
    }
}
}

UndoState makeMove(Board& board, const Move& move) {
    UndoState undo;
    undo.captured = board.at(move.to);
    undo.prevCastling = board.castlingRights();
    undo.prevEnPassant = board.enPassantSquare();
    undo.prevHalfmoveClock = board.halfmoveClock();

    Piece moving = board.at(move.from);
    board.clearSquare(move.from);
    board.setPiece(move.to, moving);

    std::uint8_t rights = board.castlingRights();
    stripCastlingForSquare(rights, move.from);
    stripCastlingForSquare(rights, move.to);
    board.setCastlingRights(rights);

    board.setEnPassantSquare(NoSquare);

    if (moving.type == PieceType::Pawn || !undo.captured.isEmpty()) {
        board.setHalfmoveClock(0);
    } else {
        board.setHalfmoveClock(board.halfmoveClock() + 1);
    }
    if (board.sideToMove() == Color::Black) {
        board.setFullmoveNumber(board.fullmoveNumber() + 1);
    }
    board.setSideToMove(opposite(board.sideToMove()));

    return undo;
}

void unmakeMove(Board& board, const Move& move, const UndoState& undo) {
    Color prevSide = opposite(board.sideToMove());
    board.setSideToMove(prevSide);
    if (prevSide == Color::Black) {
        board.setFullmoveNumber(board.fullmoveNumber() - 1);
    }

    board.setCastlingRights(undo.prevCastling);
    board.setEnPassantSquare(undo.prevEnPassant);
    board.setHalfmoveClock(undo.prevHalfmoveClock);

    Piece moved = board.at(move.to);
    if (undo.captured.isEmpty()) {
        board.clearSquare(move.to);
    } else {
        board.setPiece(move.to, undo.captured);
    }
    board.setPiece(move.from, moved);
}


}