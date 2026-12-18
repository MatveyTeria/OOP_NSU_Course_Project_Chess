#include "chesslib/ConsolePlayer.h"

#include "chesslib/MoveGenerator.h"
#include "chesslib/MoveValidator.h"

#include <iostream>
#include <string>

namespace chesslib
{

void ConsolePlayer::request_move(
    const Board& board,
    MoveCallback callback
)
{
    MoveGenerator generator;
    MoveValidator validator;

    const auto moves = generator.generate(board);

    std::cout << "Enter move (e.g. e2e4, e7e8q): ";

    std::string input;

    while (std::cin >> input)
    {
        for (const Move& move : moves)
        {
            if (!validator.is_legal(board, move))
                continue;

            std::string notation;

            notation += char('a' + file_of(move.from));
            notation += char('1' + rank_of(move.from));

            notation += char('a' + file_of(move.to));
            notation += char('1' + rank_of(move.to));

            if (move.type == MoveType::Promotion)
            {
                constexpr char promotion_chars[] = {
                    'q', 'n', 'b', 'r'
                };

                const char promotion =
                    promotion_chars[static_cast<int>(move.promo)];

                notation += promotion;
            }

            if (input == notation)
            {
                callback(move);
                return;
            }
        }

        std::cout << "Invalid move. Try again: ";
    }

    // Поток ввода закрыт: продолжать партию невозможно.
    throw std::runtime_error("Input stream is closed");
}

}