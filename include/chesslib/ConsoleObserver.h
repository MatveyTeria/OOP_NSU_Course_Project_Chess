#pragma once

#include <iostream>
#include <optional>
#include <ostream>

#include "IGameObserver.h"

namespace chesslib
{

class ConsoleObserver final : public IGameObserver
{
public:
    explicit ConsoleObserver(std::ostream& output = std::cout);

    void on_board_changed(
        const Board& board,
        std::optional<Move> last_move
    ) override;

private:
    std::ostream& output_;

    void print_move_counters(const Board& board);
    char piece_to_char(uint8_t piece) const;
    void print_board(const Board& board);
    void print_move(const Move& move);
};

}