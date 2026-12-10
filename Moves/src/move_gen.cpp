#include "../include/move_gen.hpp"
#include "attacks.hpp"

namespace apex {

namespace {

void addPawnMoves(const Board& board, Square sq, Color side, std::vector<Move>& moves) {
    int r = rankOf(sq);
    int f = fileOf(sq);
    int dir = (side == Color::White) ? 1 : -1;
    int startRank = (side == Color::White) ? 1 : 6;

    int oneRank = r + dir;
    if (isOnBoard(oneRank, f)) {
        Square oneSq = makeSquare(oneRank, f);
        if (board.at(oneSq).isEmpty()) {
            moves.push_back(Move{sq, oneSq});

            int twoRank = r + 2 * dir;
            if (r == startRank && isOnBoard(twoRank, f)) {
                Square twoSq = makeSquare(twoRank, f);
                if (board.at(twoSq).isEmpty()) {
                    moves.push_back(Move{sq, twoSq, PieceType::None, MoveFlag::DoublePawnPush});
                }
            }
        }
    }

    for (int df: {-1, 1}) {
        if (isOnBoard(oneRank, f + df)) {
            Square captureSq = makeSquare(oneRank, f + df);
            Piece target = board.at(captureSq);
            if (!target.isEmpty() && target.color == opposite(side)) {
                moves.push_back(Move{sq, captureSq});
            }
        }
    }
}

void addKnightMoves(const Board& board, Square sq, Color side, std::vector<Move>& moves) {
    constexpr int knightOffsets[8][2] = {
        {2, 1}, {2, -1}, {-2, 1}, {-2, -1},
        {1, 2}, {1, -2}, {-1, 2}, {-1, -2}
    };
    int r = rankOf(sq);
    int f = fileOf(sq);

    for (const auto& [dr, df]: knightOffsets) {
        int nr = r + dr;
        int nf = f + df;
        if (isOnBoard(nr, nf)) {
            Square targetSq = makeSquare(nr, nf);
            Piece target = board.at(targetSq);
            if (target.isEmpty() || target.color != side) {
                moves.push_back(Move{sq, targetSq});
            }
        }
    }
}

void addSlidingMoves(const Board& board, Square sq, Color side, const int dirs[][2],
                    int dirCount, std::vector<Move>& moves) {
    int r = rankOf(sq);
    int f = fileOf(sq);

    for (int i = 0; i < dirCount; i++) {
        int dr = dirs[i][0];
        int df = dirs[i][1];
        int nr = r + dr;
        int nf = f + df;

        while (isOnBoard(nr, nf)) {
            Square targetSq = makeSquare(nr, nf);
            Piece target = board.at(targetSq);
            if (target.isEmpty()) {
                moves.push_back(Move{sq, targetSq});
            } else {
                if (target.color != side) {
                    moves.push_back(Move{sq, targetSq});
                }
                break;
            }
            nr += dr;
            nf += df;
        }
    }
}

void addKingMoves(const Board& board, Square sq, Color side, std::vector<Move>& moves) {
    int r = rankOf(sq);
    int f = fileOf(sq);

    for (int dr = -1; dr <= 1; dr++) {
        for (int df = -1; df <= 1; df++) {
            if (dr == 0 && df == 0) {
                continue;
            }
            int nr = r + dr;
            int nf = f + df;
            if (isOnBoard(nr, nf)) {
                Square targetSq = makeSquare(nr, nf);
                Piece target = board.at(targetSq);
                if (target.isEmpty() || target.color != side) {
                    moves.push_back(Move{sq, targetSq});
                }
            }
        }
    }
}

} // namespace

std::vector<Move> generatePseudoLegalMoves(const Board& board) {
    constexpr int diagDirs[4][2] = {{1, 1}, {1, -1}, {-1, 1}, {-1, -1}};
    constexpr int straightDirs[4][2] = {{1,0}, {-1, 0}, {0, 1}, {0, -1}};

    Color side = board.sideToMove();
    std::vector<Move> moves;
    moves.reserve(64);

    for (Square sq = 0; sq < 64; sq++) {
        Piece p = board.at(sq);
        if (p.isEmpty() || p.color != side) {
            continue;
        }

        switch (p.type) {
            case PieceType::Pawn:
                addPawnMoves(board, sq, side, moves);
                break;
            case PieceType::Knight:
                addKnightMoves(board, sq, side, moves);
                break;
            case PieceType::Bishop:
                addSlidingMoves(board, sq, side, diagDirs, 4, moves);
                break;
            case PieceType::Rook:
                addSlidingMoves(board, sq, side, straightDirs, 4, moves);
                break;
            case PieceType::Queen:
                addSlidingMoves(board, sq, side, diagDirs, 4, moves);
                addSlidingMoves(board, sq, side, straightDirs, 4, moves);
                break;
            case PieceType::King:
                addKingMoves(board, sq, side, moves);
                break;
            default:
                break;
        }
    }
    return moves;
}

std::vector<Move> generateLegalMoves(Board& board) {
    Color side = board.sideToMove();
    std::vector<Move> pseudo = generatePseudoLegalMoves(board);
    std::vector<Move> legal;
    legal.reserve(pseudo.size());

    for (const Move& m: pseudo) {
        UndoState undo = makeMove(board, m);
        if (!isInCheck(board, side)) {
            legal.push_back(m);
        }
        unmakeMove(board, m, undo);
    }
    return legal;
}


}