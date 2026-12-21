#include "chesslib/BotPlayer.h"

#include "chesslib/MoveGenerator.h"
#include "chesslib/MoveValidator.h"

#include "engine/MoveOrderer.h"
#include "engine/TranspositionTable.h"

#include <limits>
#include <stdexcept>
#include <vector>
#include <iostream>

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
    double alpha,
    double beta,
    const MoveGenerator& generator,
    const MoveValidator& validator,
    TranspositionTable& table,
    const MoveOrderer& orderer
) {
    // Запоминаем исходное окно поиска.
    const double original_alpha = alpha;
    const double original_beta = beta;

    // Проверяем таблицу транспозиций.
    const auto cached = table.find(board, depth);

    if (cached.has_value()) {
        if (result != nullptr)
            *result = cached->best_move;

        if (cached->bound == BoundType::Exact)
            return cached->score;

        if (cached->bound == BoundType::LowerBound)
            alpha = std::max(alpha, cached->score);
        else if (cached->bound == BoundType::UpperBound)
            beta = std::min(beta, cached->score);

        if (alpha >= beta)
            return cached->score;
    }

    // Получаем только легальные ходы.
    std::vector<Move> legal_moves;

    for (const Move& move : generator.generate(board)) {
        if (validator.is_legal(board, move))
            legal_moves.push_back(move);
    }

    // Проверяем мат или пат даже на глубине 0.
    if (legal_moves.empty())
        return evaluate_terminal(board, ply, validator);
    
    orderer.order(legal_moves, board, cached);

    // Обычная оценка позиции на границе поиска.
    if (depth <= 0)
        return evaluate(board);

    const bool maximizing =
        board.side_to_move() == Color::White;

    double best_score = maximizing
        ? -std::numeric_limits<double>::infinity()
        :  std::numeric_limits<double>::infinity();

    Move best_move{};

    for (const Move& move : legal_moves) {
        const Board next_board = board.make_move(move);

        const double score = recursive_minimax(
            next_board,
            nullptr,
            depth - 1,
            ply + 1,
            alpha,
            beta,
            generator,
            validator,
            table,
            orderer
        );

        if (maximizing) {
            if (score > best_score) {
                best_score = score;
                best_move = move;
            }

            alpha = std::max(alpha, best_score);
        }
        else {
            if (score < best_score) {
                best_score = score;
                best_move = move;
            }

            beta = std::min(beta, best_score);
        }

        // Дальнейшие ходы не могут повлиять на результат.
        if (alpha >= beta)
            break;
    }

    if (result != nullptr)
        *result = best_move;

    // Определяем тип полученной оценки.
    BoundType bound = BoundType::Exact;

    if (best_score <= original_alpha)
        bound = BoundType::UpperBound;
    else if (best_score >= original_beta)
        bound = BoundType::LowerBound;

    table.store(
        board,
        best_score,
        best_move,
        depth,
        bound
    );

    return best_score;
}

} // namespace

void BotPlayer::request_move(
    const Board& board,
    MoveCallback callback
) {
    if (!callback)
        throw std::invalid_argument("MoveCallback is empty");
    
    int search_depth = 6;

    MoveGenerator generator;
    MoveValidator validator;

    // Проверяем наличие легальных ходов.
    int legal_moves = 0;

    for (const Move& move : generator.generate(board)) {
        if (validator.is_legal(board, move)) {
            legal_moves++;
        }
    }
    if (legal_moves < 10)
        search_depth = 7;
    if (legal_moves > 25)
        search_depth = 5;
    if (legal_moves > 35)
        search_depth = 4;


    if (legal_moves == 0)
        throw std::runtime_error("BotPlayer: no legal moves available");

    Move best_move{};
    
    auto score = recursive_minimax(
        board,
        &best_move,
        search_depth,
        0,
        -std::numeric_limits<double>::infinity(),
        std::numeric_limits<double>::infinity(),
        generator,
        validator,
        table_,
        move_orderer_
    );

    auto stats = table_.stats();
    std::cout << "Transposition table:\n";
    std::cout << "hits:" << stats.hits << "\n";
    std::cout << "misses: " << stats.misses << "\n";
    std::cout << "percent: " << (double)stats.hits / (stats.hits + stats.misses) * 100 << " %\n";
    std::cout << "Position score: " << score << "\n";
    
    callback(best_move);
}


} // namespace chesslib
