#include "engine/TranspositionTable.h"

namespace chesslib {

std::optional<TranspositionEntry> TranspositionTable::find(
    const Board& board,
    int depth
) {
    const auto found = table_.find(board.zobrist());

    if (found == table_.end()){
        ++stats_.misses;
        return std::nullopt;
    }
    if (found->second.depth < depth) {
        ++stats_.misses;
        return std::nullopt;
    }
    ++stats_.hits;
    return found->second;
}

void TranspositionTable::store(
    const Board& board,
    double score,
    Move best_move,
    int depth,
    BoundType bound
) {
    const uint64_t key = board.zobrist();

    auto found = table_.find(key);

    // Не заменяем результат более глубокого поиска
    // результатом менее глубокого поиска.
    if (found != table_.end() && found->second.depth > depth)
        return;

    table_.insert_or_assign(
        key,
        TranspositionEntry{score, best_move, depth, bound}
    );
}

void TranspositionTable::clear() {
    table_.clear();
}

} // namespace chesslib
