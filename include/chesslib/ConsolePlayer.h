#pragma once

#include "IPlayer.h"

namespace chesslib
{

class ConsolePlayer final : public IPlayer
{
public:
    void request_move(
        const Board& board,
        MoveCallback callback
    ) override;
};

}