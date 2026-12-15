#include "../include/move_gen.hpp"
#include "attacks.hpp"

namespace apex {

namespace {

void addPawnStep(Square from, Square to, bool isPromo, std::vector<Move>& moves) {
    if (isPromo) {
        for (PieceType pt: {PieceType::Queen, PieceType::Rook, PieceType::Bishop, PieceType::Knight}) {
            moves.push_back(Move{from, to, pt, MoveFlag::Promotion});
        }
    } else {
        moves.push_back(Move{from, to});
    }
}

void addPawnMoves(const Board& board, Square sq, Color side, std::vector<Move>& moves) {
    int r = rankOf(sq);
    int f = fileOf(sq);
    int dir = (side == Color::White) ? 1 : -1;
    int startRank = (side == Color::White) ? 1 : 6;
    int promoRank = (side == Color::White) ? 7 : 0;

    int oneRank = r + dir;
    if (isOnBoard(oneRank, f)) {
        Square oneSq = makeSquare(oneRank, f);
        if (board.at(oneSq).isEmpty()) {
            addPawnStep(sq, oneSq, oneRank == promoRank, moves);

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
                addPawnStep(sq, captureSq, oneRank == promoRank, moves);
            } else if (captureSq == board.enPassantSquare()) {
                moves.push_back(Move{sq, captureSq, PieceType::None, MoveFlag::EnPassant});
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

// common sliding moves for rook, bishop & queen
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

    // castling
    Color opp = opposite(side);
    std::uint8_t rights = board.castlingRights();
    if (side == Color::White && sq == 4 && !isSquareAttacked(board, 4, opp)) {
        if ((rights & WhiteKingSide) && board.at(5).isEmpty() && board.at(6).isEmpty()
            && !isSquareAttacked(board, 5, opp) && !isSquareAttacked(board, 6, opp)) {
            moves.push_back(Move{4, 6, PieceType::None, MoveFlag::CastleKingSide});
        }
        if ((rights & WhiteQueenSide) && board.at(1).isEmpty() && board.at(2).isEmpty() && board.at(3).isEmpty()
           && !isSquareAttacked(board, 3, opp) && !isSquareAttacked(board, 2, opp)) {
            moves.push_back(Move{4, 2, PieceType::None, MoveFlag::CastleQueenSide});
        }
    }
    else if (side == Color::Black && sq == 60 && !isSquareAttacked(board, 60, opp)) {
        if ((rights & BlackKingSide) && board.at(61).isEmpty() && board.at(62).isEmpty()
            && !isSquareAttacked(board, 61, opp) && !isSquareAttacked(board, 62, opp)) {
            moves.push_back(Move{60, 62, PieceType::None, MoveFlag::CastleKingSide});
        }
        if ((rights & BlackQueenSide) && board.at(57).isEmpty() && board.at(58).isEmpty() && board.at(59).isEmpty()
           && !isSquareAttacked(board, 59, opp) && !isSquareAttacked(board, 58, opp)) {
            moves.push_back(Move{59, 58, PieceType::None, MoveFlag::CastleQueenSide});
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

// make sure pseudo moves don't leave king in check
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