#include "board_widget.hpp"
#include <QGridLayout>
#include "attacks.hpp"
#include "promotion_dialog.hpp"
#include "rules.hpp"
#include <QMessageBox>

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
    bool checked = isInCheck(*board_, board_->sideToMove());
    Square kingSq = board_->kingSquare(board_->sideToMove());

    for (Square sq = 0; sq < 64; sq++) {
        squares_[sq]->setPiece(board_->at(sq));
        squares_[sq]->setSelected(sq == selectedSquare);
        squares_[sq]->setInCheck(checked && sq == kingSq);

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
                Move chosen = m;
                if (m.flag == MoveFlag::Promotion) {
                    PieceType picked = PromotionDialog::ask(board_->sideToMove(), this);
                    for (const Move& cand: legalMoves_) {
                        if (cand.from == selectedSquare && cand.to == sq && cand.promotion == picked) {
                            chosen = cand;
                            break;
                        }
                    }
                }

                makeMove(*board_, chosen);
                selectedSquare = NoSquare;
                legalMoves_ = generateLegalMoves(*board_);
                refresh();

                GameStatus status = getGameStatus(*board_, legalMoves_);
                if (status != GameStatus::Ongoing) {
                    gameOver_ = true;
                    QString msg;
                    if (status == GameStatus::Checkmate) {
                        QString winner = (board_->sideToMove() == Color::White) ? "Black" : "White";
                        msg = "Checkmate! " + winner + " wins!";
                    } else if (status == GameStatus::Stalemate) {
                        msg = "Draw by stalemate.";
                    } else if (status == GameStatus::DrawFiftyMove) {
                        msg = "Draw by 50-move rule.";
                    } else if (status == GameStatus::DrawInsufficientMaterial) {
                        msg = "Draw by insufficient material.";
                    }
                    QMessageBox::information(this, "Game Over", msg);
                }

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