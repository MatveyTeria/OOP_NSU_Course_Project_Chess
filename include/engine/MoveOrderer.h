#pragma once

#include "chesslib/Board.h"
#include "chesslib/Move.h"
#include "TranspositionTable.h"

#include <optional>
#include <vector>

namespace chesslib {

class MoveOrderer {
public:
    void order(
        std::vector<Move>& moves,
        const Board& board,
        const std::optional<TranspositionEntry>& cached
    ) const;

private:
    int evaluate_move(
        const Board& board,
        const Move& move,
        const std::optional<TranspositionEntry>& cached
    ) const;

    int piece_value(PieceType type) const;
};

} // namespace chesslib