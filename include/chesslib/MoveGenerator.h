
#pragma once

#include <vector>

#include "Board.h"
#include "Move.h"
#include "MoveValidator.h"

namespace chesslib {

class MoveGenerator {
public:
    // Генерирует все псевдолегальные ходы
    // для стороны, которой сейчас принадлежит ход.
    //
    // Возвращённые ходы не обязательно легальны:
    // король может оставаться под шахом,
    // а связанная фигура может открыть линию атаки.
    std::vector<Move> generate(const Board& board) const;

private:
    MoveValidator validator_;

    void generate_pawn_moves(
        const Board& board,
        Square from,
        std::vector<Move>& moves
    ) const;

    void generate_knight_moves(
        const Board& board,
        Square from,
        std::vector<Move>& moves
    ) const;

    void generate_sliding_moves(
        const Board& board,
        Square from,
        std::vector<Move>& moves,
        const int directions[][2],
        int direction_count
    ) const;

    void generate_king_moves(
        const Board& board,
        Square from,
        std::vector<Move>& moves
    ) const;

    void add_move(
        const Board& board,
        Move move,
        std::vector<Move>& moves
    ) const;

    void add_promotion_moves(
        const Board& board,
        Square from,
        Square to,
        MoveType type,
        std::vector<Move>& moves
    ) const;
};

} // namespace chesslib
