#include "../include/attacks.hpp"

namespace apex {
bool isSquareAttacked(const Board& board, Square sq, Color byColor) {
    int r = rankOf(sq);
    int f = fileOf(sq);

    int pawnRank = (byColor == Color::White) ? r - 1 : r + 1;
    for (int df: {-1, 1}) {
        if (isOnBoard(pawnRank, f + df) &&
            board.at(makeSquare(pawnRank, f + df))
            == Piece{PieceType::Pawn, byColor}) {
            return true;
            }
    }

    constexpr int knightOffsets[8][2] = {
        {2, 1}, {2, -1}, {-2, 1}, {-2, -1},
        {1, 2}, {1, -2}, {-1, 2}, {-1, -2}
    };
    for (const auto& [dr, df]: knightOffsets) {
        if (isOnBoard(r + dr, f + df) &&
            board.at(makeSquare(r + dr, f + df))
            == Piece{PieceType::Knight, byColor}) {
            return true;
        }
    }

    for (int dr = -1; dr <= 1; dr++) {
        for (int df = -1; df <= 1; df++) {
            if (dr == 0 && df == 0) {
                continue;
            }
            if (isOnBoard(r + dr, f + df) &&
                board.at(makeSquare(r + dr, f + df))
                == Piece{PieceType::King, byColor}) {
                return true;
            }
        }
    }

    constexpr int diagDirs[4][2] = {{1, 1}, {1, -1}, {-1, 1}, {-1, -1}};
    for (const auto& [dr, df]: diagDirs) {
        int nr = r + dr;
        int nf = f + df;
        while (isOnBoard(nr, nf)) {
            Piece p = board.at(makeSquare(nr, nf));
            if (!p.isEmpty()) {
                if (p.color == byColor && (p.type == PieceType::Bishop ||
                    p.type == PieceType::Queen)) {
                    return true;
                }
                break;
            }
            nr += dr;
            nf += df;
        }
    }

    constexpr int straightDirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    for (const auto& [dr, df]: straightDirs) {
        int nr = r + dr;
        int nf = f + df;
        while (isOnBoard(nr, nf)) {
            Piece p = board.at(makeSquare(nr, nf));
            if (!p.isEmpty()) {
                if (p.color == byColor && (p.type == PieceType::Rook ||
                    p.type == PieceType::Queen)) {
                    return true;
                }
                break;
            }
            nr += dr;
            nf += df;
        }
    }

    return false;
}

bool isInCheck(const Board& board, Color side) {
    Square kingSq = board.kingSquare(side);
    if (kingSq == NoSquare) {
        return false;
    }
    return isSquareAttacked(board,kingSq, opposite(side));
}

}
