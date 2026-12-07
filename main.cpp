#include "main_window.hpp"
#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    Q_INIT_RESOURCE(resources);

    apex::MainWindow window;
    window.show();
    return app.exec();
}