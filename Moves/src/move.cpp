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
    undo.prevCastling = board.castlingRights();
    undo.prevEnPassant = board.enPassantSquare();
    undo.prevHalfmoveClock = board.halfmoveClock();

    // enpassant capture
    if (move.flag == MoveFlag::EnPassant) {
        Square capSq = makeSquare(rankOf(move.from), fileOf(move.to));
        undo.captured = board.at(capSq);
        board.clearSquare(capSq);
    } else {
        undo.captured = board.at(move.to);
    }

    // handling promotion case
    Piece moving = board.at(move.from);
    board.clearSquare(move.from);
    if (move.flag == MoveFlag::Promotion) {
        board.setPiece(move.to, Piece{move.promotion, moving.color});
    } else {
        board.setPiece(move.to, moving);
    }

    // castling rights, moving king & rook
    std::uint8_t rights = board.castlingRights();
    stripCastlingForSquare(rights, move.from);
    stripCastlingForSquare(rights, move.to);
    board.setCastlingRights(rights);
    if (move.flag == MoveFlag::CastleKingSide) {
        Square rookFrom = static_cast<Square>(move.from + 3); // h1 or h8
        Square rookTo = static_cast<Square>(move.from + 1); // f1 or f8
        board.setPiece(rookTo,  board.at(rookFrom));
        board.clearSquare(rookFrom);
    } else if (move.flag == MoveFlag::CastleQueenSide) {
        Square rookFrom = static_cast<Square>(move.from - 4); // a1 or a8
        Square rookTo = static_cast<Square>(move.from - 1); // d1 or d8
        board.setPiece(rookTo, board.at(rookFrom));
        board.clearSquare(rookFrom);
    }

    if (move.flag == MoveFlag::DoublePawnPush) {
        board.setEnPassantSquare(static_cast<Square>((move.from + move.to) / 2));
    } else {
        board.setEnPassantSquare(NoSquare);
    }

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

    // 1. undo rook if castling
    if (move.flag == MoveFlag::CastleKingSide) {
        Square rookFrom = static_cast<Square>(move.from + 3);
        Square rookTo   = static_cast<Square>(move.from + 1);
        board.setPiece(rookFrom, board.at(rookTo));
        board.clearSquare(rookTo);
    } else if (move.flag == MoveFlag::CastleQueenSide) {
        Square rookFrom = static_cast<Square>(move.from - 4);
        Square rookTo   = static_cast<Square>(move.from - 1);
        board.setPiece(rookFrom, board.at(rookTo));
        board.clearSquare(rookTo);
    }
    // 2. restore move.to (and captured pawn for enpassant before placing piece on move.from)
    if (move.flag == MoveFlag::EnPassant) {
        board.clearSquare(move.to);
        Square capSq = makeSquare(rankOf(move.from), fileOf(move.to));
        board.setPiece(capSq, undo.captured);
    } else if (undo.captured.isEmpty()) {
        board.clearSquare(move.to);
    } else {
        board.setPiece(move.to, undo.captured);
    }

    // 3. put original piece (or un-promoted) back on move.from
    if (move.flag == MoveFlag::Promotion) {
        board.setPiece(move.from, Piece{PieceType::Pawn, prevSide});
    } else {
        board.setPiece(move.from, moved);
    }
}


}