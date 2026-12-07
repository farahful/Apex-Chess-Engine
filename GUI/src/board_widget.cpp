#include "board_widget.hpp"
#include <QGridLayout>

namespace apex {

BoardWidget::BoardWidget(Board* board, QWidget* parent) : board_(board), QWidget(parent){
     auto* grid = new QGridLayout(this);
     grid->setSpacing(0);
     grid->setContentsMargins(0, 0, 0, 0);

     for (Square sq = 0; sq < 64; sq++) {
         auto* cell = new BoardSquare(sq, this);
         squares_[sq] = cell;
         grid->addWidget(cell, 7 - rankOf(sq), fileOf(sq));
         connect(cell, &BoardSquare::clicked, this, &BoardWidget::onSquareClick);
     }

     refresh();
}

void BoardWidget::refresh() {
    for (Square sq = 0; sq < 64; sq++) {
        squares_[sq]->setPiece(board_->at(sq));
        squares_[sq]->setSelected(sq == selectedSquare);
    }
}

void BoardWidget::onSquareClick(Square sq) {
    if (selectedSquare == sq) {
        selectedSquare = NoSquare;
    } else if (!board_->at(sq).isEmpty()) {
        selectedSquare = sq;
    } else {
        selectedSquare = NoSquare;
    }
    refresh();
}



}