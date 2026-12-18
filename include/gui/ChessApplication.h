#pragma once

#include <memory>

#include <QMainWindow>

#include "chesslib/Game.h"
#include "chesslib/HumanPlayer.h"

#include "gui/ChessBoardWidget.h"
#include "gui/GuiGameObserver.h"

namespace chesslib
{

class ChessApplication
{
public:
    ChessApplication(
        std::unique_ptr<Game> game,
        HumanPlayer& human_player
    );

    void show();

private:
    QMainWindow window_;

    ChessBoardWidget* board_widget_ = nullptr;

    std::unique_ptr<Game> game_;
    std::shared_ptr<GuiGameObserver> observer_;

    HumanPlayer& human_player_;

    void setup_window();
    void connect_signals();
};

}