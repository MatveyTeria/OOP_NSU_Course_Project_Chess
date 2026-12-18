#include "gui/ChessBoardWidget.h"

#include <QGridLayout>

namespace chesslib
{

ChessBoardWidget::ChessBoardWidget(QWidget* parent)
    : QWidget(parent)
{
    create_board();
}

void ChessBoardWidget::create_board()
{
    auto* layout = new QGridLayout(this);

    layout->setSpacing(0);
    layout->setContentsMargins(0, 0, 0, 0);

    for (int rank = 7; rank >= 0; --rank)
    {
        for (int file = 0; file < 8; ++file)
        {
            const int square = rank * 8 + file;

            auto* button = new QPushButton(this);

            button->setSizePolicy(
                QSizePolicy::Expanding,
                QSizePolicy::Expanding
            );

            const bool is_light = (rank + file) % 2 == 0;

            if (is_light)
            {
                button->setStyleSheet(
                    "QPushButton { background-color: #F0D9B5; border: none; }"
                    "QPushButton:hover { background-color: #E8CFA5; }"
                );
            }
            else
            {
                button->setStyleSheet(
                    "QPushButton { background-color: #bf8e66; border: none; }"
                    "QPushButton:hover { background-color: #A77953; }"
                );
            }

            connect(button, &QPushButton::clicked, this, [this, square]()
            {
                emit square_clicked(square);
            });

            squares_[square] = button;

            layout->addWidget(button, 7 - rank, file);
        }
    }

    setLayout(layout);
}

} // namespace chesslib