#include "chesslib/MoveGenerator.h"

namespace chesslib {

namespace {

constexpr int knight_directions[8][2] = {
    {1, 2}, {2, 1}, {2, -1}, {1, -2},
    {-1, -2}, {-2, -1}, {-2, 1}, {-1, 2}
};

constexpr int bishop_directions[4][2] = {
    {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
};

constexpr int rook_directions[4][2] = {
    {1, 0}, {-1, 0}, {0, 1}, {0, -1}
};

constexpr int queen_directions[8][2] = {
    {1, 0}, {-1, 0}, {0, 1}, {0, -1},
    {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
};

constexpr int king_directions[8][2] = {
    {1, 0}, {-1, 0}, {0, 1}, {0, -1},
    {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
};

constexpr PieceType promotions[4] = {
    PieceType::Queen,
    PieceType::Rook,
    PieceType::Bishop,
    PieceType::Knight
};

constexpr bool is_inside_board(int file, int rank) noexcept {
    return file >= 0 && file < 8 &&
           rank >= 0 && rank < 8;
}

} // namespace

void MoveGenerator::add_move(
    const Board& board,
    Move move,
    std::vector<Move>& moves
) const {
    if (validator_.is_pseudo_legal(board, move)) {
        moves.push_back(move);
    }
}

void MoveGenerator::add_promotion_moves(
    const Board& board,
    Square from,
    Square to,
    MoveType type,
    std::vector<Move>& moves
) const {
    for (PieceType promotion : promotions) {
        Move move{
            from,
            to,
            promotion,
            type
        };

        add_move(board, move, moves);
    }
}

void MoveGenerator::generate_pawn_moves(
    const Board& board,
    Square from,
    std::vector<Move>& moves
) const {
    const Color color = board.side_to_move();

    const int direction =
        color == Color::White ? 1 : -1;

    const int file = file_of(from);
    const int rank = rank_of(from);

    const int promotion_rank =
        color == Color::White ? 7 : 0;

    // Движение на одну клетку вперёд.
    const int next_rank = rank + direction;

    if (is_inside_board(file, next_rank)) {
        const Square forward = make_square(file, next_rank);

        if (is_empty(board.piece_at(forward))) {
            if (next_rank == promotion_rank) {
                add_promotion_moves(
                    board,
                    from,
                    forward,
                    MoveType::Promotion,
                    moves
                );
            }
            else {
                add_move(
                    board,
                    Move{from, forward},
                    moves
                );

                // Движение на две клетки.
                const int start_rank =
                    color == Color::White ? 1 : 6;

                const int double_rank = rank + 2 * direction;

                if (rank == start_rank &&
                    is_inside_board(file, double_rank)) {

                    const Square double_forward =
                        make_square(file, double_rank);

                    add_move(
                        board,
                        Move{from, double_forward},
                        moves
                    );
                }
            }
        }
    }

    // Взятия по диагонали и en passant.
    for (int df : {-1, 1}) {
        const int target_file = file + df;
        const int target_rank = rank + direction;

        if (!is_inside_board(target_file, target_rank)) {
            continue;
        }

        const Square to = make_square(
            target_file,
            target_rank
        );

        const uint8_t target = board.piece_at(to);

        // Обычное взятие.
        if (!is_empty(target)) {
            if (target_rank == promotion_rank) {
                add_promotion_moves(
                    board,
                    from,
                    to,
                    MoveType::Promotion,
                    moves
                );
            }
            else {
                add_move(
                    board,
                    Move{from, to},
                    moves
                );
            }
        }
        // Возможное взятие на проходе.
        else if (board.ep_file() == target_file) {
            add_move(
                board,
                Move{
                    from,
                    to,
                    PieceType::Queen,
                    MoveType::EnPassant
                },
                moves
            );
        }
    }
}

void MoveGenerator::generate_knight_moves(
    const Board& board,
    Square from,
    std::vector<Move>& moves
) const {
    const int file = file_of(from);
    const int rank = rank_of(from);

    for (const auto& direction : knight_directions) {
        const int target_file = file + direction[0];
        const int target_rank = rank + direction[1];

        if (!is_inside_board(target_file, target_rank)) {
            continue;
        }

        const Square to = make_square(
            target_file,
            target_rank
        );

        add_move(board, Move{from, to}, moves);
    }
}

void MoveGenerator::generate_sliding_moves(
    const Board& board,
    Square from,
    std::vector<Move>& moves,
    const int directions[][2],
    int direction_count
) const {
    const int file = file_of(from);
    const int rank = rank_of(from);

    for (int i = 0; i < direction_count; ++i) {
        const int df = directions[i][0];
        const int dr = directions[i][1];

        int target_file = file + df;
        int target_rank = rank + dr;

        while (is_inside_board(target_file, target_rank)) {
            const Square to = make_square(
                target_file,
                target_rank
            );

            const uint8_t target = board.piece_at(to);

            // Свою фигуру бить нельзя.
            if (!is_empty(target) &&
                color_of(target) == board.side_to_move()) {
                break;
            }

            add_move(board, Move{from, to}, moves);

            // После первой встреченной фигуры луч заканчивается.
            if (!is_empty(target)) {
                break;
            }

            target_file += df;
            target_rank += dr;
        }
    }
}

void MoveGenerator::generate_king_moves(
    const Board& board,
    Square from,
    std::vector<Move>& moves
) const {
    const int file = file_of(from);
    const int rank = rank_of(from);

    for (const auto& direction : king_directions) {
        const int target_file = file + direction[0];
        const int target_rank = rank + direction[1];

        if (!is_inside_board(target_file, target_rank)) {
            continue;
        }

        const Square to = make_square(
            target_file,
            target_rank
        );

        add_move(board, Move{from, to}, moves);
    }

    // Короткая и длинная рокировки.
    const int home_rank =
        board.side_to_move() == Color::White ? 0 : 7;

    if (from != make_square(4, home_rank)) {
        return;
    }

    add_move(
        board,
        Move{
            from,
            make_square(6, home_rank),
            PieceType::Queen,
            MoveType::Castle
        },
        moves
    );

    add_move(
        board,
        Move{
            from,
            make_square(2, home_rank),
            PieceType::Queen,
            MoveType::Castle
        },
        moves
    );
}

std::vector<Move> MoveGenerator::generate(
    const Board& board
) const {
    std::vector<Move> moves;

    // В начальной позиции обычно около 20 псевдолегальных
    // ходов, поэтому это удобная стартовая ёмкость.
    moves.reserve(64);

    for (int square = 0; square < 64; ++square) {
        const Square from = static_cast<Square>(square);

        const uint8_t piece = board.piece_at(from);

        if (is_empty(piece) ||
            color_of(piece) != board.side_to_move()) {
            continue;
        }

        switch (type_of(piece)) {

        case PieceType::Pawn:
            generate_pawn_moves(board, from, moves);
            break;

        case PieceType::Knight:
            generate_knight_moves(board, from, moves);
            break;

        case PieceType::Bishop:
            generate_sliding_moves(
                board,
                from,
                moves,
                bishop_directions,
                4
            );
            break;

        case PieceType::Rook:
            generate_sliding_moves(
                board,
                from,
                moves,
                rook_directions,
                4
            );
            break;

        case PieceType::Queen:
            generate_sliding_moves(
                board,
                from,
                moves,
                queen_directions,
                8
            );
            break;

        case PieceType::King:
            generate_king_moves(board, from, moves);
            break;

        }
    }

    return moves;
}

} // namespace chesslib
