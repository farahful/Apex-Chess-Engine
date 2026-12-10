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
     legalMoves_ = generateLegalMoves(*board_);
     refresh();
}

void BoardWidget::refresh() {
    for (Square sq = 0; sq < 64; sq++) {
        squares_[sq]->setPiece(board_->at(sq));
        squares_[sq]->setSelected(sq == selectedSquare);

        bool isLegal = false;
        if (selectedSquare != NoSquare) {
            for (const Move& m: legalMoves_) {
                if (m.from == selectedSquare && m.to == sq) {
                    isLegal = true;
                    break;
                }
            }
        }
        squares_[sq]->setLegalTarget(isLegal);
    }
}

void BoardWidget::onSquareClick(Square sq) {
    if (selectedSquare != NoSquare) {
        for (const Move& m: legalMoves_) {
            if (m.from == selectedSquare && m.to == sq) {
                makeMove(*board_, m);
                selectedSquare = NoSquare;
                legalMoves_ = generateLegalMoves(*board_);
                refresh();
                return;
            }
        }
    }
    if (selectedSquare == sq) {
        selectedSquare = NoSquare;
    } else if (!board_->at(sq).isEmpty()
        && board_->at(sq).color == board_->sideToMove()) {
        selectedSquare = sq;
    } else {
        selectedSquare = NoSquare;
    }
    refresh();
}



}