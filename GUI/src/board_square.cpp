#include "board_square.hpp"

#include <QMouseEvent>
#include <QPainter>
#include <QString>
#include <QSvgRenderer>

namespace apex {

namespace {
QString pieceSvgPath(Piece p) {
    QString color = (p.color == Color::White) ? "w" : "b";
    QString type;
    switch (p.type) {
        case PieceType::Pawn:   type = "P"; break;
        case PieceType::Knight: type = "N"; break;
        case PieceType::Bishop: type = "B"; break;
        case PieceType::Rook:   type = "R"; break;
        case PieceType::Queen:  type = "Q"; break;
        case PieceType::King:   type = "K"; break;
        default: return {};
    }
    return ":/pieces/" + color + type + ".svg";
}
} // namespace

BoardSquare::BoardSquare(Square sq, QWidget* parent) : square_(sq), QWidget(parent), isLight_((rankOf(sq) + fileOf(sq)) % 2 != 0){
    setMinimumSize(64, 64);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

void BoardSquare::setPiece(Piece p) {
    piece_ = p;
    update();
}
void BoardSquare::setSelected(bool selected) {
    isSelected_ = selected;
    update();
}
void BoardSquare::setLegalTarget(bool legal) {
    isLegalTarget_ = legal;
    update();
}
void BoardSquare::setInCheck(bool inCheck) {
    isInCheck_ = inCheck;
    update();
}

void BoardSquare::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    QColor bg = isLight_ ? QColor(203, 206, 214) : QColor(84, 96, 117);
    if (isSelected_) {
        bg = QColor(117, 132, 153);
    }
    if (isInCheck_) {
        bg = QColor(215, 75, 75);
    }
    painter.fillRect(rect(), bg);

    if (!piece_.isEmpty()) {
        QSvgRenderer renderer(pieceSvgPath(piece_));
        renderer.render(&painter, rect().adjusted(4, 4, -4, -4));
    }

    if (isLegalTarget_) {
        painter.setRenderHint(QPainter::Antialiasing);
        if (piece_.isEmpty()) {
            painter.setBrush(QColor(0, 0, 0, 55));
            painter.setPen(Qt::NoPen);
            int r = width() / 6;
            painter.drawEllipse(rect().center(), r, r);
        } else {
            painter.setBrush(Qt::NoBrush);
            painter.setPen(QPen(QColor(0, 0, 0, 75), 5));
            painter.drawEllipse(rect().adjusted(4, 4, -4, -4));
        }
    }
}

void BoardSquare::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        emit clicked(square_);
    }
}

}