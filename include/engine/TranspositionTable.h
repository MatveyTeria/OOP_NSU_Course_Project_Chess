#pragma once

#include "chesslib/Board.h"
#include "chesslib/Move.h"

#include <cstdint>
#include <optional>
#include <unordered_map>

namespace chesslib {

enum class BoundType {
    Exact,
    LowerBound,
    UpperBound
};

struct TranspositionEntry {
    double score;
    Move best_move;
    int depth;
    BoundType bound;
};

struct TranspositionStats {
    uint64_t hits = 0;
    uint64_t misses = 0;
    uint64_t stores = 0;
};

class TranspositionTable {
public:
    std::optional<TranspositionEntry> find(
        const Board& board,
        int depth
    );

    void store(
        const Board& board,
        double score,
        Move best_move,
        int depth,
        BoundType bound = BoundType::Exact
    );

    void clear();
 
    const TranspositionStats& stats() const {
        return stats_;
    }
private:
    TranspositionStats stats_;
    std::unordered_map<uint64_t, TranspositionEntry> table_;
};

} // namespace chesslib
