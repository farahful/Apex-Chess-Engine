#include "board.hpp"
#include "rules.hpp"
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

void checkStatus(std::string_view name, std::string_view fen, GameStatus expected) {
    Board board;
    board.loadFEN(fen);
    auto legal = generateLegalMoves(board);
    GameStatus got = getGameStatus(board, legal);
    bool ok = (got == expected);
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << "\n";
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

    // testing game status
    checkStatus("Fool's Mate", "rnb1kbnr/pppp1ppp/8/4p3/6Pq/5P2/PPPPP2P/RNBQKBNR w KQkq - 1 3", GameStatus::Checkmate);
    checkStatus("Stalemate", "7k/5Q2/6K1/8/8/8/8/8 b - - 0 1", GameStatus::Stalemate);
    checkStatus("30 Quiet Moves (Still Ongoing)", "8/8/4k3/8/8/4K3/4R3/8 w - - 60 40", GameStatus::Ongoing);
    checkStatus("K+B vs K Draw", "8/8/4k3/8/8/4K3/4B3/8 w - - 0 1", GameStatus::DrawInsufficientMaterial);

    return 0;
}