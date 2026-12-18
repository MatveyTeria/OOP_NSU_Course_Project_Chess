#pragma once

#include "chesslib/IGameObserver.h"
#include "gui/ChessBoardWidget.h"

namespace chesslib
{

class GuiGameObserver final : public IGameObserver
{
public:
    explicit GuiGameObserver(ChessBoardWidget& board_widget);

    void on_board_changed(
        const Board& board,
        std::optional<Move> last_move
    ) override;

private:
    ChessBoardWidget& board_widget_;
};

}