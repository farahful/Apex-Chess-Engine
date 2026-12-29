# ApexChess

A modular C++20 chess engine and Qt 6 desktop GUI built from scratch.

## Overview

ApexChess separates board state, move generation, game rules, search/evaluation, and desktop UI into independent CMake libraries. The core engine uses a 64-square mailbox representation verified against Perft positions, paired with a responsive Qt 6 interface where the AI searches asynchronously on a background thread.

## Features

### Implemented
- **Board & FEN:** 64-square mailbox board representation, piece/square primitives, and full FEN parsing.
- **Move Generation & Rules:** Complete legal move generation with reversible `makeMove` / `unmakeMove` (`UndoState`), including castling, en passant, and pawn promotion, along with check, checkmate, stalemate, 50-move rule, and insufficient material detection.
- **Search & Evaluation:** Negamax search with alpha-beta pruning, mate-distance scoring, and material evaluation.
- **Desktop GUI (Qt 6):** Interactive chessboard with SVG piece rendering, legal-move target highlights, check indicator, promotion picker dialog, game-over dialogs, and non-blocking AI play on a worker thread.
- **Verification:** Dedicated Perft (including Kiwipete) and engine unit test executables.

### Planned / In Progress
- **Zobrist Hashing & Transposition Tables:** Incremental position hashing and caching to avoid redundant position evaluations.
- **Evaluation Heuristics:** Piece-square tables and quiescence search for stronger tactical and positional play.
- **GUI & Play Modes:** 2-player local mode, move undo, before/after last-move square highlights, and a move list / game analysis panel.

## Project Structure

```text
Apex-Chess-Engine/
├── Board/      # 64-square mailbox representation, types, and FEN loader
├── Moves/      # Attack detection, legal move generation, and make/unmake
├── Game/       # Checkmate, stalemate, and draw rule evaluation
├── Engine/     # Material evaluation and alpha-beta Negamax search
├── GUI/        # Qt 6 chessboard widgets, SVG icons, dialogs, and AI thread
├── Tests/      # Perft and engine test suites
└── main.cpp    # Application entry point
```

## Requirements

- C++20 compatible compiler (GCC 13+, Clang 16+, or MSVC 2022)
- CMake 3.24+
- Qt 6 (`Widgets`, `Svg`)

## Build & Run

Configure and build:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

Run the desktop GUI:

```bash
./build/apex
```

Run the test suites:

```bash
./build/Tests/perft_tests
./build/Tests/engine_tests
```

## References

- [Chess Programming Wiki](https://www.chessprogramming.org/) — Board representation, move generation, Perft, search, and evaluation algorithms
- [MinimalChessEngine](https://github.com/lithander/MinimalChessEngine) — Minimal, milestone-driven chess engine design
- [Sarah](https://github.com/lostnthought/sarah) — Compact C chess engine reference
- [Yukari](https://github.com/yukarichess) — Chess engine architecture and search reference
- [Kohai-Chess](https://github.com/MichaelB7/Kohai-Chess) — C++ UCI chess engine reference
