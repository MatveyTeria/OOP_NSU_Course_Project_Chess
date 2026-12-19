#include "chesslib/ConsoleObserver.h"

namespace chesslib
{

ConsoleObserver::ConsoleObserver(std::ostream& output)
    : output_(output) {}

char ConsoleObserver::piece_to_char(uint8_t piece) const {
    if (is_empty(piece))
        return '.';

    constexpr char symbols[] = {
        'P', 'N', 'B', 'R', 'Q', 'K',
        'p', 'n', 'b', 'r', 'q', 'k'
    };

    return symbols[piece];
}

void ConsoleObserver::print_board(const Board& board) {
    output_ << "\n";

    for (int rank = 7; rank >= 0; --rank) {
        output_ << rank + 1 << "  ";

        for (int file = 0; file < 8; ++file) {
            const Square square = make_square(file, rank);

            output_ << piece_to_char(board.piece_at(square)) << ' ';
        }
        output_ << '\n';
    }
    output_ << "\n   a b c d e f g h\n\n";
    output_ << "Side to move: "
            << (board.side_to_move() == Color::White ? "White" : "Black")
            << "\n";
}

void ConsoleObserver::print_move(const Move& move)
{
    output_ << "Last move: ";
    output_ << char('a' + file_of(move.from))
            << char('1' + rank_of(move.from));
    output_ << char('a' + file_of(move.to))
            << char('1' + rank_of(move.to));

    if (move.type == MoveType::Promotion) {
        constexpr char symbols[] = {
            '?', 'n', 'b', 'r', 'q', '?'
        };

        output_ << symbols[static_cast<int>(move.promo)];
    }

    output_ << "\n";
}

void ConsoleObserver::print_move_counters(const Board& board) {
    output_ << "Move counter: " << char(board.halfmove_clock());
}

void ConsoleObserver::on_board_changed(
    const Board& board,
    std::optional<Move> last_move) {
    output_ << "\n-----------------------------\n";
    print_move_counters(board);

    if (last_move.has_value())
        print_move(*last_move);

    print_board(board);

    output_ << "-----------------------------\n";
}

}