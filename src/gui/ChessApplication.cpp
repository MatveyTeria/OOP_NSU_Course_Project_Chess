#include "gui/ChessApplication.h"

#include <QSizePolicy>

namespace chesslib
{

ChessApplication::ChessApplication(
    std::unique_ptr<Game> game,
    HumanPlayer& human_player
)
    : game_(std::move(game)),
      human_player_(human_player)
{
    setup_window();
    connect_signals();

    observer_ = std::make_shared<GuiGameObserver>(*board_widget_);
    game_->add_observer(observer_);
}

void ChessApplication::setup_window()
{
    board_widget_ = new ChessBoardWidget(&window_);

    window_.setCentralWidget(board_widget_);
    window_.setWindowTitle("Chess");
    window_.resize(640, 640);
}

void ChessApplication::connect_signals()
{
    QObject::connect(
        board_widget_,
        &ChessBoardWidget::square_clicked,
        [this](int square)
        {
            human_player_.handle_square_clicked(
                static_cast<Square>(square)
            );
        }
    );
}

void ChessApplication::show()
{
    window_.show();

    // Запускаем игру после отображения окна.
    game_->start();
}

}