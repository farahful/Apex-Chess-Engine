#include "search.hpp"
#include "attacks.hpp"
#include "eval.hpp"
#include "move_gen.hpp"
#include <algorithm>

namespace apex {

namespace {

int negamax(Board& board, int depth, int ply, std::uint64_t& nodes) {
    nodes++;

    // base case
    if (depth == 0) {
        return evaluate(board);
    }

    std::vector<Move> moves = generateLegalMoves(board);
    // no legal moves, either check/stale mate
    if (moves.empty()) {
        if (isInCheck(board, board.sideToMove())) {
            return -MateScore + ply;
        }
        return 0;
    }

    int bestScore = -Infinity;
    for (const Move& m: moves) {
        UndoState undo = makeMove(board, m);

        // negate the opponent's best reply to get our score
        int score = -negamax(board, depth - 1, ply + 1, nodes);
        unmakeMove(board, m, undo);

        bestScore = std::max(bestScore, score);
    }
    return bestScore;
}

}

SearchResult findBestMove(Board& board, int depth) {
    SearchResult result;
    std::vector<Move> moves = generateLegalMoves(board);
    if (moves.empty()) return result;

    int bestScore = -Infinity;
    for (const Move& m: moves) {
        UndoState undo = makeMove(board, m);
        int score = -negamax(board, depth - 1, 1, result.nodes);
        unmakeMove(board, m, undo);

        if (score > bestScore) {
            bestScore = score;
            result.bestMove = m;
        }
    }

    result.score = bestScore;
    return result;
}

}