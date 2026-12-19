#include "engine/MoveOrderer.h"

#include <algorithm>

namespace chesslib {

int MoveOrderer::piece_value(PieceType type) const {
    switch (type) {
        case PieceType::Pawn:   return 100;
        case PieceType::Knight: return 300;
        case PieceType::Bishop: return 300;
        case PieceType::Rook:   return 500;
        case PieceType::Queen:  return 900;
        case PieceType::King:   return 10000;
    }

    return 0;
}

int MoveOrderer::evaluate_move(
    const Board& board,
    const Move& move,
    const std::optional<TranspositionEntry>& cached
) const {
    if (cached.has_value() && move == cached->best_move)
        return 1000000;

    int score = 0;

    if (move.type == MoveType::Promotion)
        score += 100000 + piece_value(move.promo);

    uint8_t captured_piece = board.piece_at(move.to);

    if (move.type == MoveType::EnPassant) {
        const Color opponent =
            board.side_to_move() == Color::White
                ? Color::Black
                : Color::White;

        captured_piece = make_piece(opponent, PieceType::Pawn);
    }

    if (!is_empty(captured_piece)) {
        const PieceType attacker =
            type_of(board.piece_at(move.from));

        score += 10000
            + piece_value(type_of(captured_piece)) * 10
            - piece_value(attacker);
    }

    return score;
}

void MoveOrderer::order(
    std::vector<Move>& moves,
    const Board& board,
    const std::optional<TranspositionEntry>& cached
) const {
    std::stable_sort(
        moves.begin(),
        moves.end(),
        [&](const Move& a, const Move& b) {
            return evaluate_move(board, a, cached)
                 > evaluate_move(board, b, cached);
        }
    );
}

} // namespace chesslib