#pragma once

#include "apex/Position.h"

#include <optional>
#include <string>
#include <string_view>

namespace apex {

inline constexpr std::string_view startingFen =
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

std::optional<Position> parseFen(std::string_view fen);
std::string toFen(const Position& position);

}