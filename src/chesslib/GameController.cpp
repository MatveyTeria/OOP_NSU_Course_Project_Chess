
#include "chesslib/GameController.h"

#include "chesslib/ConsolePlayer.h"
#include "chesslib/BotPlayer.h"
#include "chesslib/ConsoleObserver.h"

#include <stdexcept>
#include <utility>

namespace chesslib
{

void GameController::start_human_vs_computer(
    bool human_plays_white
)
{
    std::unique_ptr<IPlayer> white_player;
    std::unique_ptr<IPlayer> black_player;

    if (human_plays_white)
    {
        white_player = std::make_unique<ConsolePlayer>();
        black_player = std::make_unique<BotPlayer>();
    }
    else
    {
        white_player = std::make_unique<BotPlayer>();
        black_player = std::make_unique<ConsolePlayer>();
    }

    auto observer = std::make_shared<ConsoleObserver>();

    start_game(
        Board::start_position(),
        std::move(white_player),
        std::move(black_player),
        {observer}
    );
}

void GameController::start_human_vs_human()
{
    auto white_player = std::make_unique<ConsolePlayer>();
    auto black_player = std::make_unique<ConsolePlayer>();

    auto observer = std::make_shared<ConsoleObserver>();

    start_game(
        Board::start_position(),
        std::move(white_player),
        std::move(black_player),
        {observer}
    );
}

void GameController::start_game(
    Board initial_board,
    std::unique_ptr<IPlayer> white_player,
    std::unique_ptr<IPlayer> black_player,
    std::vector<std::shared_ptr<IGameObserver>> observers
)
{
    if (!white_player || !black_player)
    {
        throw std::invalid_argument(
            "GameController requires two players"
        );
    }

    Game game(
        std::move(white_player),
        std::move(black_player),
        std::move(initial_board)
    );

    for (auto& observer : observers)
    {
        game.add_observer(std::move(observer));
    }

    // Основной игровой цикл.
    while (game.has_legal_moves())
    {
        game.play_turn();
    }
}

} // namespace chesslib
