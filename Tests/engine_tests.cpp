#include "board.hpp"
#include "search.hpp"
#include <iostream>
#include <string>
#include <string_view>

using namespace apex;

std::string sqStr(Square sq) {
    if (sq >= 64) return "-";
    return {static_cast<char>('a' + fileOf(sq)), static_cast<char>('1' + rankOf(sq))};
}

void checkBestMove(std::string_view name, std::string_view fen, int depth,
                   Square expectedFrom, Square expectedTo) {
    Board board;
    board.loadFEN(fen);
    SearchResult res = findBestMove(board, depth);

    bool ok = (res.bestMove.from == expectedFrom && res.bestMove.to == expectedTo);
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name
              << " -> picked " << sqStr(res.bestMove.from) << sqStr(res.bestMove.to)
              << " (expected " << sqStr(expectedFrom) << sqStr(expectedTo)
              << ", score: " << res.score << ", nodes: " << res.nodes << ")\n";
}

int main() {
    // 1. white back-rank Mate in 1: Ra1 -> a8# (0 -> 56)
    checkBestMove("White Mate in 1", "6k1/5ppp/8/8/8/8/8/R5K1 w - - 0 1", 2, 0, 56);

    // 2. white wins free Black Queen: Re1 -> e5 (4 -> 36)
    checkBestMove("White Free Queen", "4k3/8/8/4q3/8/8/8/4R1K1 w - - 0 1", 2, 4, 36);

    // 3. exact mirror — Black wins free White Queen: Re8 -> e4 (60 -> 28)
    checkBestMove("Black Free Queen", "4r1k1/8/8/8/4Q3/8/8/4K3 b - - 0 1", 2, 60, 28);

    return 0;
}