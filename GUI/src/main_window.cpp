#include "main_window.hpp"

namespace apex {

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("Apex Chess");
    boardWidget_ = new BoardWidget(&board_, this);
    setCentralWidget(boardWidget_);
    resize(640, 640);
}

}