#include "gui/GuiGameObserver.h"

namespace chesslib
{

GuiGameObserver::GuiGameObserver(ChessBoardWidget& board_widget)
    : board_widget_(board_widget)
{
}

void GuiGameObserver::on_board_changed(
    const Board& board,
    std::optional<Move> last_move
)
{
    board_widget_.set_position(board, last_move);
}

}