#pragma once

#include "../../cmake-build-debug/qt_headers/QtCore/qtmetamacros.h"
#include "../../cmake-build-debug/qt_headers/QtWidgets/QWidget"
#include "types.hpp"

#include <QDialog>

namespace apex {

class PromotionDialog : public QDialog {
    Q_OBJECT

public:
    explicit PromotionDialog(Color side, QWidget* parent = nullptr);
    static PieceType ask(Color side, QWidget* parent = nullptr);

private:
    PieceType choice_ = PieceType::Queen; // default choice
};

}