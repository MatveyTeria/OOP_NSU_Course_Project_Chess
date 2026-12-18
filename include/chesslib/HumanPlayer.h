#pragma once

#include <optional>

#include "IPlayer.h"

namespace chesslib
{

class HumanPlayer : public IPlayer
{
public:
    void request_move(
        const Board& board,
        MoveCallback callback
    ) override;

    void handle_square_clicked(Square square);

private:
    std::optional<Square> selected_square_;

    Board current_board_;
    MoveCallback callback_;
};

}