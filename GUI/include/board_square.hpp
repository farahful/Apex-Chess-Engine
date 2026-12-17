#pragma once

#include "types.hpp"
#include <QWidget>

namespace apex {

class BoardSquare : public QWidget {
    Q_OBJECT

public:
    explicit BoardSquare(Square sq, QWidget* parent = nullptr);
    void setPiece(Piece p);
    void setSelected(bool selected);
    void setLegalTarget(bool legal);
    void setInCheck(bool inCheck);

    signals:
    void clicked(Square sq);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;

private:
    Square square_;
    Piece piece_{};
    bool isLight_ = false;
    bool isSelected_ = false;
    bool isLegalTarget_ = false;
    bool isInCheck_ = false;
};

}