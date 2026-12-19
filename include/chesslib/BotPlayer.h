#pragma once

#include <functional>

#include "Board.h"
#include "Move.h"
#include "engine/TranspositionTable.h"
#include "engine/MoveOrderer.h"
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
private:
    TranspositionTable table_;
    MoveOrderer move_orderer_;
};

}