#pragma once

#include "board.hpp"
#include "board_widget.hpp"
#include <QMainWindow>

namespace apex {

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* Parent = nullptr);

public:
    Board board_;
    BoardWidget* boardWidget_ = nullptr;
};

}
