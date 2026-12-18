#pragma once

#include <optional>

#include "Board.h"
#include "Move.h"

namespace chesslib
{

class IGameObserver
{
public:
    virtual ~IGameObserver() = default;

    virtual void on_board_changed(
        const Board& board,
        std::optional<Move> last_move
    ) = 0;
};

}