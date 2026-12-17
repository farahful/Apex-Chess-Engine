#include "rules.hpp"
#include "attacks.hpp"

namespace apex {
bool isInsufficientMaterial(const Board& board) {
    int minorCount = 0;
    int bishopCount = 0;
    int bishopSquareColor = -1;

    for (Square sq = 0; sq < 64; sq++) {
        Piece p = board.at(sq);
        if (p.isEmpty() || p.type == PieceType::King) continue;
        if (p.type == PieceType::Pawn || p.type == PieceType::Rook
            || p.type == PieceType::Queen) {
            return false;
            }

        // knight or bishop
        minorCount++;
        if (p.type == PieceType::Bishop) {
            int sqColor = (rankOf(sq) + fileOf(sq)) % 2;
            if (bishopSquareColor == -1) {
                bishopSquareColor = sqColor;
            } else if (bishopSquareColor != sqColor) {
                return false;
            }
            bishopCount++;
        }
    }
    return minorCount <= 1 || (minorCount == 2 && bishopCount == 2);
}

GameStatus getGameStatus(const Board& board, const std::vector<Move>& legalMoves) {
    if (legalMoves.empty()) {
        return isInCheck(board, board.sideToMove()) ? GameStatus::Checkmate : GameStatus::Stalemate;
    }
    if (board.halfmoveClock() >= 100) {
        return GameStatus::DrawFiftyMove;
    }
    if (isInsufficientMaterial(board)) {
        return GameStatus::DrawInsufficientMaterial;
    }
    return GameStatus::Ongoing;
}

}