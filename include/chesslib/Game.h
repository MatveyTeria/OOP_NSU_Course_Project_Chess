#pragma once

#include <array>
#include <memory>
#include <optional>
#include <vector>

#include "Board.h"
#include "IPlayer.h"
#include "IGameObserver.h"

namespace chesslib {

class Game {
public:
    // Game принимает владение обоими игроками.
    Game(
        std::unique_ptr<IPlayer> white_player,
        std::unique_ptr<IPlayer> black_player,
        Board initial_board = Board::start_position()
    );

    // Запрашивает ход у текущего игрока.
    // После получения хода обновляет позицию и уведомляет наблюдателей.
    void play_turn();

    bool has_legal_moves() const; // Для проверки завершения игры. Нет ходов - конец игры

    // Возвращает текущую позицию только для чтения.
    const Board& board() const noexcept;

    // Возвращает true, если сейчас ход белых.
    bool is_white_turn() const noexcept;

    // Добавляет наблюдателя и сразу передаёт ему текущую позицию.
    void add_observer(std::shared_ptr<IGameObserver> observer);

    // Удаляет наблюдателя.
    void remove_observer(
        const std::shared_ptr<IGameObserver>& observer
    );

private:
    static constexpr std::size_t color_index(Color color) noexcept {
        return static_cast<std::size_t>(color);
    }

    // Уведомляет всех зарегистрированных наблюдателей.
    void notify_observers(std::optional<Move> last_move);

    Board board_;

    // Индекс 0 — белые, индекс 1 — чёрные.
    std::array<std::unique_ptr<IPlayer>, 2> players_;

    // Зарегистрированные наблюдатели.
    std::vector<std::shared_ptr<IGameObserver>> observers_;
};

} // namespace chesslib