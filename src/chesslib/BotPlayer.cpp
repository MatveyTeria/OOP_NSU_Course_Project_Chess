
#include "chesslib/BotPlayer.h"

#include "chesslib/MoveGenerator.h"
#include "chesslib/MoveValidator.h"

#include <limits>
#include <stdexcept>
#include <vector>

namespace chesslib
{

namespace
{

constexpr double kMateScore = 100000.0;

// Материальная ценность фигур.
double piece_value(PieceType type)
{
    switch (type)
    {
        case PieceType::Pawn:   return 1.0;
        case PieceType::Knight: return 3.0;
        case PieceType::Bishop: return 3.0;
        case PieceType::Rook:   return 5.0;
        case PieceType::Queen:  return 9.0;
        case PieceType::King:   return 0.0;
    }

    return 0.0;
}

// Положительная оценка выгодна белым, отрицательная — чёрным.
double evaluate(const Board& board)
{
    double score = 0.0;

    for (Square square = 0; square < 64; ++square)
    {
        const uint8_t piece = board.piece_at(square);

        if (is_empty(piece))
            continue;

        const double value = piece_value(type_of(piece));

        if (color_of(piece) == Color::White)
            score += value;
        else
            score -= value;
    }

    return score;
}

// Проверяет, находится ли король указанного цвета под шахом.
bool is_king_in_check(
    const Board& board,
    Color king_color,
    const MoveValidator& validator
)
{
    for (Square square = 0; square < 64; ++square)
    {
        const uint8_t piece = board.piece_at(square);

        if (is_empty(piece))
            continue;

        if (color_of(piece) != king_color)
            continue;

        if (type_of(piece) != PieceType::King)
            continue;

        const Color opponent =
            king_color == Color::White
                ? Color::Black
                : Color::White;

        return validator.is_square_attacked(
            board,
            square,
            opponent
        );
    }

    // В корректной шахматной позиции король обязательно существует.
    return false;
}

// Оценка терминальной позиции.
// ply — количество полуходов от начальной позиции поиска.
double evaluate_terminal(
    const Board& board,
    int ply,
    const MoveValidator& validator
)
{
    const Color side = board.side_to_move();

    if (is_king_in_check(board, side, validator))
    {
        // Мат поставлен стороне, которая должна сделать ход.
        if (side == Color::White)
            return -kMateScore + ply;

        return kMateScore - ply;
    }

    // Нет легальных ходов, но король не под шахом — пат.
    return 0.0;
}

double recursive_minimax(
    const Board& board,
    Move* result,
    int depth,
    int ply,
    const MoveGenerator& generator,
    const MoveValidator& validator
)
{
    // Получаем только легальные ходы.
    std::vector<Move> legal_moves;

    for (const Move& move : generator.generate(board))
    {
        if (validator.is_legal(board, move))
            legal_moves.push_back(move);
    }

    // Проверяем мат или пат даже на глубине 0.
    if (legal_moves.empty())
    {
        return evaluate_terminal(board, ply, validator);
    }

    // Обычная оценка позиции на границе поиска.
    if (depth <= 0)
        return evaluate(board);

    const bool maximizing =
        board.side_to_move() == Color::White;

    double best_score = maximizing
        ? -std::numeric_limits<double>::infinity()
        :  std::numeric_limits<double>::infinity();

    for (const Move& move : legal_moves)
    {
        const Board next_board = board.make_move(move);

        const double score = recursive_minimax(
            next_board,
            nullptr,
            depth - 1,
            ply + 1,
            generator,
            validator
        );

        if (maximizing)
        {
            if (score > best_score)
            {
                best_score = score;

                if (result != nullptr)
                    *result = move;
            }
        }
        else
        {
            if (score < best_score)
            {
                best_score = score;

                if (result != nullptr)
                    *result = move;
            }
        }
    }

    return best_score;
}

} // namespace

void BotPlayer::request_move(
    const Board& board,
    MoveCallback callback
)
{
    if (!callback)
        throw std::invalid_argument("MoveCallback is empty");

    constexpr int search_depth = 4;

    MoveGenerator generator;
    MoveValidator validator;

    Move best_move{};

    const double score = recursive_minimax(
        board,
        &best_move,
        search_depth,
        0,
        generator,
        validator
    );

    // Если ходов нет, recursive_minimax вернёт оценку терминальной
    // позиции, но best_move останется неинициализированным.
    // Поэтому отдельно проверяем наличие легальных ходов.
    bool has_legal_move = false;

    for (const Move& move : generator.generate(board))
    {
        if (validator.is_legal(board, move))
        {
            has_legal_move = true;
            break;
        }
    }

    if (!has_legal_move)
    {
        throw std::runtime_error(
            "BotPlayer: no legal moves available"
        );
    }

    (void)score;
    callback(best_move);
}

} // namespace chesslib
