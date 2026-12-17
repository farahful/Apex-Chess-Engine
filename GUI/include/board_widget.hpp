#pragma once

#include "board.hpp"
#include "board_square.hpp"
#include "move_gen.hpp"
#include <QWidget>
#include <array>
#include <vector>

namespace apex {

class BoardWidget : public QWidget {
    Q_OBJECT

public:
    explicit BoardWidget(Board* board, QWidget* parent = nullptr);
    void refresh();

private slots:
    void onSquareClick(Square sq);

private:
    Board* board_;
    std::array<BoardSquare*, 64> squares_{};
    Square selectedSquare = NoSquare;
    std::vector<Move> legalMoves_;
    bool gameOver_ = false;
};

}