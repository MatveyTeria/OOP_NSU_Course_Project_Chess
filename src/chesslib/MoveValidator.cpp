#include "chesslib/MoveValidator.h"

#include <cstdlib>

namespace chesslib {

namespace {

constexpr Color opposite(Color color) noexcept {
    return color == Color::White
        ? Color::Black
        : Color::White;
}

constexpr bool is_valid_square(int square) noexcept {
    return square >= 0 && square < 64;
}

constexpr bool is_valid_promotion(PieceType type) noexcept {
    return type == PieceType::Queen ||
           type == PieceType::Rook  ||
           type == PieceType::Bishop ||
           type == PieceType::Knight;
}

constexpr int sign(int value) noexcept {
    return (value > 0) - (value < 0);
}

} // namespace

bool MoveValidator::is_path_clear(
    const Board& board,
    Square from,
    Square to
) const noexcept {
    const int df = file_of(to) - file_of(from);
    const int dr = rank_of(to) - rank_of(from);

    const int step_file = sign(df);
    const int step_rank = sign(dr);

    int file = file_of(from) + step_file;
    int rank = rank_of(from) + step_rank;

    while (file != file_of(to) || rank != rank_of(to)) {
        const Square square = make_square(file, rank);

        if (!is_empty(board.piece_at(square))) {
            return false;
        }

        file += step_file;
        rank += step_rank;
    }

    return true;
}

bool MoveValidator::is_castling_pseudo_legal(
    const Board& board,
    Move move
) const noexcept {
    const Color color = board.side_to_move();

    const int home_rank =
        color == Color::White ? 0 : 7;

    const Square king_from = make_square(4, home_rank);

    if (move.from != king_from) {
        return false;
    }

    const int destination_file = file_of(move.to);

    const bool king_side = destination_file == 6;
    const bool queen_side = destination_file == 2;

    if (!king_side && !queen_side) {
        return false;
    }

    const Square king_to = make_square(
        destination_file,
        home_rank
    );

    if (move.to != king_to) {
        return false;
    }

    const uint8_t rights = board.castling();

    const uint8_t required_right =
        color == Color::White
            ? (king_side ? Castle::WhiteKing
                         : Castle::WhiteQueen)
            : (king_side ? Castle::BlackKing
                         : Castle::BlackQueen);

    if ((rights & required_right) == 0) {
        return false;
    }

    const uint8_t king = board.piece_at(king_from);

    if (is_empty(king) ||
        color_of(king) != color ||
        type_of(king) != PieceType::King) {
        return false;
    }

    const Square rook_square = make_square(
        king_side ? 7 : 0,
        home_rank
    );

    const uint8_t rook = board.piece_at(rook_square);

    if (is_empty(rook) ||
        color_of(rook) != color ||
        type_of(rook) != PieceType::Rook) {
        return false;
    }

    // При короткой рокировке проверяется f и g.
    // При длинной — d, c и b.
    const int first_file = king_side ? 5 : 1;
    const int last_file = king_side ? 6 : 3;

    for (int file = first_file; file <= last_file; ++file) {
        if (!is_empty(
            board.piece_at(make_square(file, home_rank))
        )) {
            return false;
        }
    }

    return true;
}

bool MoveValidator::is_pseudo_legal(
    const Board& board,
    Move move
) const noexcept {
    if (!is_valid_square(move.from) ||
        !is_valid_square(move.to) ||
        move.from == move.to) {
        return false;
    }

    const uint8_t moving = board.piece_at(move.from);
    const uint8_t target = board.piece_at(move.to);

    if (is_empty(moving)) {
        return false;
    }

    const Color us = board.side_to_move();
    const Color them = opposite(us);

    if (color_of(moving) != us) {
        return false;
    }

    // Нельзя брать свои фигуры или короля противника.
    if (!is_empty(target)) {
        if (color_of(target) == us ||
            type_of(target) == PieceType::King) {
            return false;
        }
    }

    const int df = file_of(move.to) - file_of(move.from);
    const int dr = rank_of(move.to) - rank_of(move.from);

    const int abs_df = std::abs(df);
    const int abs_dr = std::abs(dr);

    switch (type_of(moving)) {

    case PieceType::Pawn: {
        const int direction =
            us == Color::White ? 1 : -1;

        const int start_rank =
            us == Color::White ? 1 : 6;

        const int promotion_rank =
            us == Color::White ? 7 : 0;

        const bool reaches_promotion =
            rank_of(move.to) == promotion_rank;

        if (reaches_promotion) {
            if (move.type != MoveType::Promotion ||
                !is_valid_promotion(move.promo)) {
                return false;
            }
        }
        else if (move.type == MoveType::Promotion) {
            return false;
        }

        if (move.type == MoveType::EnPassant) {
            if (abs_df != 1 ||
                dr != direction ||
                !is_empty(target) ||
                board.ep_file() != file_of(move.to) ||
                rank_of(move.to) !=
                    (us == Color::White ? 5 : 2)) {
                return false;
            }

            const Square captured_square =
                us == Color::White
                    ? Square(move.to - 8)
                    : Square(move.to + 8);

            const uint8_t captured =
                board.piece_at(captured_square);

            return !is_empty(captured) &&
                   color_of(captured) == them &&
                   type_of(captured) == PieceType::Pawn;
        }

        if (move.type != MoveType::Normal &&
            move.type != MoveType::Promotion) {
            return false;
        }

        // Движение вперёд на одну клетку.
        if (df == 0 && dr == direction) {
            return is_empty(target);
        }

        // Движение вперёд на две клетки.
        if (df == 0 &&
            dr == 2 * direction &&
            rank_of(move.from) == start_rank) {

            const Square middle = make_square(
                file_of(move.from),
                rank_of(move.from) + direction
            );

            return is_empty(board.piece_at(middle)) &&
                   is_empty(target);
        }

        // Взятие по диагонали.
        if (abs_df == 1 && dr == direction) {
            if (move.type == MoveType::Promotion ||
                !is_empty(target)) {
                return !is_empty(target);
            }
        }

        return false;
    }

    case PieceType::Knight:
        if (move.type != MoveType::Normal) {
            return false;
        }

        return (abs_df == 1 && abs_dr == 2) ||
               (abs_df == 2 && abs_dr == 1);

    case PieceType::Bishop:
        if (move.type != MoveType::Normal ||
            abs_df != abs_dr) {
            return false;
        }

        return is_path_clear(board, move.from, move.to);

    case PieceType::Rook:
        if (move.type != MoveType::Normal ||
            (df != 0 && dr != 0)) {
            return false;
        }

        return is_path_clear(board, move.from, move.to);

    case PieceType::Queen:
        if (move.type != MoveType::Normal) {
            return false;
        }

        if (df != 0 && dr != 0 && abs_df != abs_dr) {
            return false;
        }

        return is_path_clear(board, move.from, move.to);

    case PieceType::King:
        if (move.type == MoveType::Castle) {
            return is_castling_pseudo_legal(board, move);
        }

        if (move.type != MoveType::Normal) {
            return false;
        }

        return abs_df <= 1 && abs_dr <= 1;

    }

    return false;
}

bool MoveValidator::is_square_attacked(
    const Board& board,
    Square square,
    Color by_color
) const noexcept {
    if (!is_valid_square(square)) {
        return false;
    }

    const int file = file_of(square);
    const int rank = rank_of(square);

    // 1. Атаки пешек.
    const int pawn_source_rank =
        rank + (by_color == Color::White ? -1 : 1);

    for (int df : {-1, 1}) {
        const int source_file = file + df;

        if (source_file < 0 || source_file >= 8 ||
            pawn_source_rank < 0 || pawn_source_rank >= 8) {
            continue;
        }

        const Square source = make_square(
            source_file,
            pawn_source_rank
        );

        const uint8_t piece = board.piece_at(source);

        if (!is_empty(piece) &&
            color_of(piece) == by_color &&
            type_of(piece) == PieceType::Pawn) {
            return true;
        }
    }

    // 2. Атаки коней.
    constexpr int knight_moves[8][2] = {
        {1, 2}, {2, 1}, {2, -1}, {1, -2},
        {-1, -2}, {-2, -1}, {-2, 1}, {-1, 2}
    };

    for (const auto& offset : knight_moves) {
        const int f = file + offset[0];
        const int r = rank + offset[1];

        if (f < 0 || f >= 8 || r < 0 || r >= 8) {
            continue;
        }

        const uint8_t piece =
            board.piece_at(make_square(f, r));

        if (!is_empty(piece) &&
            color_of(piece) == by_color &&
            type_of(piece) == PieceType::Knight) {
            return true;
        }
    }

    // 3. Атаки короля.
    for (int df = -1; df <= 1; ++df) {
        for (int dr = -1; dr <= 1; ++dr) {
            if (df == 0 && dr == 0) {
                continue;
            }

            const int f = file + df;
            const int r = rank + dr;

            if (f < 0 || f >= 8 || r < 0 || r >= 8) {
                continue;
            }

            const uint8_t piece =
                board.piece_at(make_square(f, r));

            if (!is_empty(piece) &&
                color_of(piece) == by_color &&
                type_of(piece) == PieceType::King) {
                return true;
            }
        }
    }

    // 4. Атаки слонов, ладей и ферзей.
    constexpr int directions[8][2] = {
        {1, 0}, {-1, 0}, {0, 1}, {0, -1},
        {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
    };

    for (int d = 0; d < 8; ++d) {
        const int df = directions[d][0];
        const int dr = directions[d][1];

        int f = file + df;
        int r = rank + dr;

        while (f >= 0 && f < 8 && r >= 0 && r < 8) {
            const uint8_t piece =
                board.piece_at(make_square(f, r));

            if (!is_empty(piece)) {
                if (color_of(piece) == by_color) {
                    const PieceType type = type_of(piece);

                    const bool diagonal = d >= 4;

                    if (type == PieceType::Queen ||
                        (diagonal && type == PieceType::Bishop) ||
                        (!diagonal && type == PieceType::Rook)) {
                        return true;
                    }
                }

                // Первая фигура прерывает линию.
                break;
            }

            f += df;
            r += dr;
        }
    }

    return false;
}

bool MoveValidator::is_king_in_check(
    const Board& board,
    Color king_color
) const noexcept {
    for (int square = 0; square < 64; ++square) {
        const uint8_t piece =
            board.piece_at(static_cast<Square>(square));

        if (!is_empty(piece) &&
            color_of(piece) == king_color &&
            type_of(piece) == PieceType::King) {

            return is_square_attacked(
                board,
                static_cast<Square>(square),
                opposite(king_color)
            );
        }
    }

    // Позиция без короля не может считаться корректной
    // для проверки легальности.
    return true;
}

bool MoveValidator::is_legal(
    const Board& board,
    Move move
) const noexcept {
    if (!is_pseudo_legal(board, move)) {
        return false;
    }

    const Color us = board.side_to_move();

    // Для рокировки дополнительно проверяем:
    // 1. Начальное поле короля.
    // 2. Поле, через которое проходит король.
    // 3. Конечное поле короля.
    if (move.type == MoveType::Castle) {
        if (is_king_in_check(board, us)) {
            return false;
        }

        const int direction =
            file_of(move.to) > file_of(move.from) ? 1 : -1;

        const Square transit = make_square(
            file_of(move.from) + direction,
            rank_of(move.from)
        );

        if (is_square_attacked(
            board,
            transit,
            opposite(us)
        )) {
            return false;
        }
    }

    const Board next = board.make_move(move);

    return !is_king_in_check(next, us);
}

} // namespace chesslib
