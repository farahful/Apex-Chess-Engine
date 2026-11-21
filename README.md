# ApexChess

A C++20 bitboard chess engine and desktop GUI.

## Features (Planned / In Progress)

- **Core:** 64-bit bitboard representation, magic bitboard move generation, incremental Zobrist hashing, FEN parsing.
- **Search:** Negamax with alpha-beta pruning, Principal Variation Search (PVS), transposition table, quiescence search, null-move pruning, late move reductions (LMR).
- **Evaluation:** Tapered evaluation (PeSTO piece-square tables, pawn structure, mobility, king safety).
- **Protocol & GUI:** UCI protocol support and custom C++ GUI (Dear ImGui / SVG board rendering).

## Requirements

- C++20 compatible compiler (GCC 13+, Clang 16+, or MSVC 2022)
- CMake 3.24+

## Build

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```
