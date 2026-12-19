#include "eval.hpp"
#include "types.hpp"

namespace apex {

int pieceValue(PieceType type) {
    switch (type) {
        case PieceType::Pawn:   return 100;
        case PieceType::Knight: return 320;
        case PieceType::Bishop: return 330;
        case PieceType::Rook:   return 500;
        case PieceType::Queen:  return 900;
        default:                return 0;
    }
}

int evaluate(const Board& board) {
    int score = 0;
    for (Square sq = 0; sq < 64; sq++) {
        Piece p = board.at(sq);
        if (p.isEmpty()) continue;

        int val = pieceValue(p.type);
        score += (p.color == Color::White) ? val : -val;
    }
    return (board.sideToMove() == Color::White) ? score : -score;
}

}