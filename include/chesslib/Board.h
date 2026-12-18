#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <string_view>
#include "Square.h"
#include "Move.h"

namespace chesslib
{
// Права рокировки как битовая маска. Порядок битов:
//   q k Q K  — совместим с алгоритмом в from_fen, но порядок в FEN-строке
//   стандартный KQkq (это только про сериализацию, к битам отношения не имеет).
enum Castle : uint8_t {
    BlackQueen = 1u << 0,   // 'q'
    BlackKing  = 1u << 1,   // 'k'
    WhiteQueen = 1u << 2,   // 'Q'
    WhiteKing  = 1u << 3,   // 'K'
};

class Board {
public:
    static Board start_position();
    static Board from_fen(std::string_view fen);
    std::string to_fen() const noexcept;

    uint8_t  piece_at(Square sq) const noexcept { return cells_[sq]; }
    Color    side_to_move()    const noexcept { return side_; }
    uint8_t  castling()        const noexcept { return castling_; }
    int8_t   ep_file()         const noexcept { return ep_file_; }
    uint8_t  halfmove_clock()  const noexcept { return halfmove_clock_; }
    uint64_t zobrist()         const noexcept { return zobrist_; }

    uint64_t recompute_zobrist() const noexcept;

    Board make_move(Move m) const noexcept;

private:
    std::array<uint8_t, 64> cells_{};
    uint64_t zobrist_ = 0;
    uint8_t  castling_ = 0;
    int8_t   ep_file_  = -1;
    Color    side_     = Color::White;
    uint8_t  halfmove_clock_ = 0;
};

} // namespace chesslib