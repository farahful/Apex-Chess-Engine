#include "promotion_dialog.hpp"
#include "../../cmake-build-debug/qt_headers/QtWidgets/qboxlayout.h"
#include <QHBoxLayout>
#include <QIcon>
#include <QPushButton>

namespace apex {

PromotionDialog::PromotionDialog(Color side, QWidget* parent) : QDialog(parent) {
    setWindowTitle("Promote Pawn");

    auto* layout = new QHBoxLayout(this);
    QString prefix = (side == Color::White) ? ":/pieces/w" : ":/pieces/b";

    struct Option {
        PieceType type;
        const char* letter;
    };
    constexpr Option options[4] = {
        {PieceType::Queen, "Q"},
        {PieceType::Rook, "R"},
        {PieceType::Bishop, "B"},
        {PieceType::Knight, "N"},
    };

    for (const auto& opt: options) {
        auto* btn = new QPushButton(this);
        btn->setIcon(QIcon(prefix + opt.letter + ".svg"));
        btn->setIconSize(QSize(56, 56));
        btn->setFixedSize(72, 72);

        connect(btn, &QPushButton::clicked, this,
            [this, type = opt.type]() {
            choice_ = type;
            accept();
        });
        layout->addWidget(btn);
    }
}

PieceType PromotionDialog::ask(Color side, QWidget* parent) {
    PromotionDialog dlg(side, parent);
    dlg.exec();
    return dlg.choice_;
}

}