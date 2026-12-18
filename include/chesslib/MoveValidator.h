#pragma once

#include "Board.h"
#include "Move.h"

namespace chesslib {

class MoveValidator {
public:
    // Проверяет, соответствует ли ход геометрии
    // движения фигуры и специальным правилам шахмат.
    // Не проверяет, остаётся ли собственный король под шахом.
    bool is_pseudo_legal(const Board& board, Move move) const noexcept;

    // Проверяет полную легальность хода.
    //
    // Ход должен быть псевдолегальным.
    // После его выполнения собственный король
    // не должен находиться под атакой.
    bool is_legal(const Board& board, Move move) const noexcept;

    bool is_square_attacked(
        const Board& board,
        Square square,
        Color by_color
    ) const noexcept;

    bool is_king_in_check(
        const Board& board,
        Color king_color
    ) const noexcept;

private:
    bool is_path_clear(
        const Board& board,
        Square from,
        Square to
    ) const noexcept;

    bool is_castling_pseudo_legal(
        const Board& board,
        Move move
    ) const noexcept;
};

} // namespace chesslib