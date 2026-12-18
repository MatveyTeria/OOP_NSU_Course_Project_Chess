#include "chesslib/Game.h"

#include <algorithm>
#include <stdexcept>
#include <iostream>

#include "chesslib/MoveValidator.h"
#include "chesslib/MoveGenerator.h"

namespace chesslib {

Game::Game(
    std::unique_ptr<IPlayer> white_player,
    std::unique_ptr<IPlayer> black_player,
    Board initial_board
)
    : board_(std::move(initial_board)),
      players_{
          std::move(white_player),
          std::move(black_player)
      }
{
    if (!players_[0] || !players_[1]) {
        throw std::invalid_argument("Game requires two players");
    }
}

void Game::play_turn()
{
    std::cerr << "[Game] play_turn started\n";

    const Color current_color = board_.side_to_move();

    std::cerr << "[Game] Current color: "
              << (current_color == Color::White ? "White" : "Black")
              << '\n';

    IPlayer& player = *players_[color_index(current_color)];

    Board position = board_;
    const uint64_t initial_hash = board_.zobrist();

    std::cerr << "[Game] Calling request_move\n";

    player.request_move(
        position,
        [this, initial_hash](Move move)
        {
            std::cerr << "[Game] Callback called\n";

            // Проверяем, что позиция не изменилась с момента
            // запроса хода.
            if (board_.zobrist() != initial_hash)
            {
                std::cerr << "[Game] Position changed before callback\n";
                return;
            }

            std::cerr << "[Game] Checking move\n";

            MoveValidator validator;

            if (!validator.is_legal(board_, move))
            {
                std::cerr << "[Game] Illegal move received\n";
                return;
            }

            std::cerr << "[Game] Applying move\n";

            board_ = board_.make_move(move);

            std::cerr << "[Game] Notifying observers\n";

            notify_observers(move);

            std::cerr << "[Game] Callback finished\n";
        }
    );

    std::cerr << "[Game] request_move finished\n";
}

bool Game::has_legal_moves() const {
    MoveGenerator generator;
    MoveValidator validator;

    auto moves = generator.generate(board_);

    if (moves.empty())
        return false;
    
    for (auto move: moves) {
        if (validator.is_legal(board_, move))
            return true;
    }
    return false;
}

void Game::add_observer(
    std::shared_ptr<IGameObserver> observer
)
{
    if (!observer) {
        throw std::invalid_argument("Observer cannot be null");
    }

    const auto it = std::find(
        observers_.begin(),
        observers_.end(),
        observer
    );

    if (it != observers_.end()) {
        return;
    }

    observers_.push_back(observer);

    observer->on_board_changed(board_, std::nullopt);
}

void Game::remove_observer(
    const std::shared_ptr<IGameObserver>& observer
)
{
    observers_.erase(
        std::remove(
            observers_.begin(),
            observers_.end(),
            observer
        ),
        observers_.end()
    );
}

void Game::notify_observers(std::optional<Move> last_move)
{
    // Копируем список, чтобы безопасно пережить изменение
    // списка наблюдателей во время уведомления.
    const auto observers = observers_;

    for (const auto& observer : observers) {
        observer->on_board_changed(board_, last_move);
    }
}

const Board& Game::board() const noexcept
{
    return board_;
}

bool Game::is_white_turn() const noexcept
{
    return board_.side_to_move() == Color::White;
}

} // namespace chesslib