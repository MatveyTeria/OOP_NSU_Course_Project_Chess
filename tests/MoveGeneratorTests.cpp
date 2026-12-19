#include <gtest/gtest.h>
#include <cstdint>

#include "chesslib/Board.h"
#include "chesslib/MoveGenerator.h"
#include "chesslib/MoveValidator.h"

using namespace chesslib;

uint64_t perft(
    const Board& board,
    int depth,
    const MoveGenerator& generator,
    const MoveValidator& validator
) {
    if (depth == 0) {
        return 1;
    }

    const auto moves = generator.generate(board);

    uint64_t nodes = 0;

    for (const Move& move : moves) {
        if (!validator.is_legal(board, move)) {
            continue;
        }

        const Board next = board.make_move(move);

        nodes += perft(
            next,
            depth - 1,
            generator,
            validator
        );
    }

    return nodes;
}

TEST(MoveGeneratorTests, StartingPositionHas20PseudoLegalMoves) {
    Board board = Board::start_position();

    MoveGenerator generator;

    const auto moves = generator.generate(board);

    EXPECT_EQ(moves.size(), 20);
}

TEST(MoveGeneratorTests, StartingPositionHas20LegalMoves) {
    Board board = Board::start_position();

    MoveGenerator generator;
    MoveValidator validator;

    const auto moves = generator.generate(board);

    int legal_count = 0;

    for (Move move : moves) {
        if (validator.is_legal(board, move)) {
            ++legal_count;
        }
    }

    EXPECT_EQ(legal_count, 20);
}

TEST(MoveGeneratorTests, GeneratedMovesArePseudoLegal) {
    Board board = Board::start_position();

    MoveGenerator generator;
    MoveValidator validator;

    const auto moves = generator.generate(board);

    for (Move move : moves) {
        EXPECT_TRUE(validator.is_pseudo_legal(board, move));
    }
}

TEST(MoveGeneratorTests, PromotionGenerationIsCorrect) {
    Board board = Board::from_fen("7k/P7/8/8/8/8/8/7K w - - 0 1");

    MoveGenerator generator;
    MoveValidator validator;

    const auto moves = generator.generate(board);
    int legal_count = 0;
    for (Move move : moves) {
        if (validator.is_legal(board, move))
            legal_count++;
    }

    EXPECT_EQ(legal_count, 7); // 4 promotions and 3 king moves
}

TEST(MoveGeneratorTests, PerftTest) {
    Board board = Board::start_position();
    MoveGenerator generator;
    MoveValidator validator;
    EXPECT_EQ(perft(board, 2, generator, validator), 400);
    EXPECT_EQ(perft(board, 3, generator, validator), 8902);
    EXPECT_EQ(perft(board, 4, generator, validator), 197281);
    EXPECT_EQ(perft(board, 5, generator, validator), 4865609);
}