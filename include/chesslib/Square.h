#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <string_view>

namespace chesslib
{

using Square = uint8_t; // 0-63, a1=0, b1=1, ..., h8=63

enum class Color : uint8_t { White = 0, Black = 1 };
enum class PieceType : uint8_t { Pawn = 0, Knight, Bishop, Rook, Queen, King };

constexpr uint8_t kEmpty = 12;

constexpr uint8_t make_piece(Color c, PieceType t) noexcept {
    return uint8_t(c) * 6 + uint8_t(t);
}

constexpr Color     color_of(uint8_t p) noexcept { return Color(p / 6); }
constexpr PieceType type_of (uint8_t p) noexcept { return PieceType(p % 6); }
constexpr bool is_empty(uint8_t p) noexcept { return p == kEmpty; }

constexpr int  file_of(Square s) noexcept { return s % 8; }
constexpr int  rank_of(Square s) noexcept { return s / 8; }
constexpr Square make_square(int file, int rank) noexcept {
    return Square(rank * 8 + file);
}

} // namespace chesslib