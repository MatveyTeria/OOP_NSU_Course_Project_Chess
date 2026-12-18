#pragma once

#include <functional>

#include "Board.h"
#include "Move.h"

namespace chesslib
{

class IPlayer
{
public:
    using MoveCallback = std::function<void(Move)>;

    virtual ~IPlayer() = default;

    virtual void request_move(
        const Board& board,
        MoveCallback callback
    ) = 0;
};

}