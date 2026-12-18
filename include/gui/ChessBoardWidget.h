#pragma once

#include <QWidget>
#include <QPushButton>

#include <array>

namespace chesslib
{

class ChessBoardWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ChessBoardWidget(QWidget* parent = nullptr);

signals:
    void square_clicked(int square);

private:
    std::array<QPushButton*, 64> squares_{};

    void create_board();
};

} // namespace chesslib