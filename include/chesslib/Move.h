#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <string_view>
#include "Square.h"

namespace chesslib
{
enum class MoveType : uint8_t { Normal, Promotion, EnPassant, Castle };

struct Move {
    Square from;
    Square to;
    PieceType promo = PieceType::Queen;
    MoveType type  = MoveType::Normal;
    constexpr bool operator==(const Move&) const = default;
};
} // namespace chesslib