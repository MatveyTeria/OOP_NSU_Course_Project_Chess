#pragma once

#include <functional>

#include "Board.h"
#include "Move.h"
#include "IPlayer.h"

namespace chesslib
{

class BotPlayer : public IPlayer
{
public:
    void request_move(
        const Board& board,
        MoveCallback callback
    ) override;
};

}