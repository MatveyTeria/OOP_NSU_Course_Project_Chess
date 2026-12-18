
#include <gtest/gtest.h>

#include "chesslib/BotPlayer.h"
#include "chesslib/MoveGenerator.h"
#include "chesslib/MoveValidator.h"

#include <stdexcept>

using namespace chesslib;

class BotPlayerTests : public ::testing::Test
{
protected:
    BotPlayer bot;
    MoveGenerator generator;
    MoveValidator validator;

    Move request_move(const Board& board)
    {
        Move selected{};
        int callback_calls = 0;

        bot.request_move(
            board,
            [&](Move move)
            {
                selected = move;
                ++callback_calls;
            }
        );

        EXPECT_EQ(callback_calls, 1);

        return selected;
    }
};

// Бот должен выбирать только легальные ходы.
TEST_F(BotPlayerTests, ChoosesLegalMove)
{
    const Board board = Board::start_position();

    const Move move = request_move(board);

    EXPECT_TRUE(validator.is_legal(board, move));
}

// Если ферзь противника можно забрать бесплатно,
// бот должен предпочесть взятие.
TEST_F(BotPlayerTests, CapturesUndefendedQueen)
{
    const Board board = Board::from_fen(
        "7k/4q3/8/8/8/8/8/K3R3 w - - 0 1"
    );

    const Move move = request_move(board);

    EXPECT_EQ(move.from, make_square(4, 0)); // e1
    EXPECT_EQ(move.to, make_square(4, 6));   // e7
    EXPECT_TRUE(validator.is_legal(board, move));
}

// При превращении пешки бот должен выбирать ферзя,
// поскольку это самая ценная фигура.
TEST_F(BotPlayerTests, PromotesPawnToQueen)
{
    const Board board = Board::from_fen(
        "7k/P7/8/8/8/8/8/7K w - - 0 1"
    );

    const Move move = request_move(board);

    EXPECT_EQ(move.from, make_square(0, 6)); // a7
    EXPECT_EQ(move.to, make_square(0, 7));   // a8
    EXPECT_EQ(move.type, MoveType::Promotion);
    EXPECT_EQ(move.promo, PieceType::Queen);
    EXPECT_TRUE(validator.is_legal(board, move));
}

// В матовой позиции бот не должен возвращать случайный ход.
TEST_F(BotPlayerTests, ThrowsWhenThereAreNoLegalMoves)
{
    const Board board = Board::from_fen(
        "7k/6Q1/6K1/8/8/8/8/8 b - - 0 1"
    );

    EXPECT_THROW(
        request_move(board),
        std::runtime_error
    );
}

// Пустой callback должен приводить к ошибке.
TEST_F(BotPlayerTests, ThrowsWhenCallbackIsEmpty)
{
    const Board board = Board::start_position();

    EXPECT_THROW(
        bot.request_move(board, {}),
        std::invalid_argument
    );
}
