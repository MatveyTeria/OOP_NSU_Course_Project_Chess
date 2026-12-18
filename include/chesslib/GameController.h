
#pragma once

#include <memory>
#include <vector>

#include "Game.h"
#include "IPlayer.h"
#include "IGameObserver.h"

namespace chesslib
{

class GameController
{
public:
    // Человек против компьютера.
    void start_human_vs_computer(
        bool human_plays_white = true
    );

    // Человек против человека.
    void start_human_vs_human();

    // Универсальный запуск игры.
    void start_game(
        Board initial_board,
        std::unique_ptr<IPlayer> white_player,
        std::unique_ptr<IPlayer> black_player,
        std::vector<std::shared_ptr<IGameObserver>> observers = {}
    );
};

} // namespace chesslib
