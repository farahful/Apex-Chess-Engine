#include "apex/Fen.h"
#include "apex/Position.h"

#include <iomanip>
#include <iostream>

int main() {
    const apex::Position start = apex::Position::startingPosition();

    std::cout << start.toBoardString() << '\n';
    std::cout << "Valid invariants: " << std::boolalpha << start.hasValidInvariants() << '\n';
    std::cout << "Occupied hex:     0x" << std::hex << std::uppercase << std::setw(16)
              << std::setfill('0') << start.occupied() << std::dec << '\n';
    std::cout << "Start FEN:        " << apex::toFen(start) << '\n';

    return 0;
}
