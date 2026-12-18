#include <gtest/gtest.h>

#include <memory>

#include "chesslib/Game.h"

using namespace chesslib;

class FixedMovePlayer : public IPlayer {
public:
    explicit FixedMovePlayer(Move move)
        : move_(move)
    {
    }

    virtual void request_move(
        const Board& board,
        MoveCallback callback
    ) {
        callback(move_);
    }

private:
    Move move_;
};

TEST(GameTests, WhitePlayerMovesFirst) {
    Move white_move{
        make_square(4, 1),
        make_square(4, 3)
    };

    Move black_move{
        make_square(4, 6),
        make_square(4, 4)
    };

    Game game(
        std::make_unique<FixedMovePlayer>(white_move),
        std::make_unique<FixedMovePlayer>(black_move)
    );

    EXPECT_TRUE(game.is_white_turn());

    Move played = game.play_turn();

    EXPECT_EQ(played, white_move);
    EXPECT_FALSE(game.is_white_turn());
}

TEST(GameTests, PlayersMoveAlternately) {
    Move white_move{
        make_square(4, 1),
        make_square(4, 3)
    };

    Move black_move{
        make_square(4, 6),
        make_square(4, 4)
    };

    Game game(
        std::make_unique<FixedMovePlayer>(white_move),
        std::make_unique<FixedMovePlayer>(black_move)
    );

    EXPECT_EQ(game.play_turn(), white_move);
    EXPECT_EQ(game.play_turn(), black_move);

    EXPECT_TRUE(game.is_white_turn());
}

TEST(GameTests, BoardIsUpdatedAfterMove) {
    Move white_move{
        make_square(4, 1),
        make_square(4, 3)
    };

    Move black_move{
        make_square(4, 6),
        make_square(4, 4)
    };

    Game game(
        std::make_unique<FixedMovePlayer>(white_move),
        std::make_unique<FixedMovePlayer>(black_move)
    );

    game.play_turn();

    EXPECT_TRUE(
        is_empty(game.board().piece_at(make_square(4, 1)))
    );

    EXPECT_EQ(
        type_of(game.board().piece_at(make_square(4, 3))),
        PieceType::Pawn
    );
}

TEST(GameTests, NullPlayerThrows) {
    EXPECT_THROW(
        Game(
            nullptr,
            std::make_unique<FixedMovePlayer>(
                Move{make_square(4, 6), make_square(4, 4)}
            )
        ),
        std::invalid_argument
    );
}
