#include "board.hpp"
#include "move_gen.hpp"
#include <cstdint>
#include <iostream>
#include <string_view>

using namespace apex;

std::uint64_t perft(Board& board, int depth) {
    if (depth == 0) return 1;
    std::uint64_t nodes = 0;
    for (const Move& m : generateLegalMoves(board)) {
        UndoState undo = makeMove(board, m);
        nodes += perft(board, depth - 1);
        unmakeMove(board, m, undo);
    }
    return nodes;
}

void checkPerft(std::string_view name, std::string_view fen, int depth, std::uint64_t expected) {
    Board board;
    board.loadFEN(fen);
    std::uint64_t got = perft(board, depth);
    bool ok = (got == expected);
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << " (depth " << depth << "): "
              << got << " (expected " << expected << ")\n";
}

int main() {
    checkPerft("Startpos", startFEN, 1, 20);
    checkPerft("Startpos", startFEN, 2, 400);
    checkPerft("Startpos", startFEN, 3, 8902);
    checkPerft("Startpos", startFEN, 4, 197281);

    // famous "Kiwipete" position (tests castling, promotion, en passant, pins all at once)
    constexpr std::string_view kiwipete =
        "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1";
    checkPerft("Kiwipete", kiwipete, 1, 48);
    checkPerft("Kiwipete", kiwipete, 2, 2039);
    checkPerft("Kiwipete", kiwipete, 3, 97862);

    // enpassant horizontal pin stress test
    constexpr std::string_view epPin =
        "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1";
    checkPerft("EP-Pin", epPin, 1, 14);
    checkPerft("EP-Pin", epPin, 2, 191);
    checkPerft("EP-Pin", epPin, 3, 2812);
    checkPerft("EP-Pin", epPin, 4, 43238);

    return 0;
}