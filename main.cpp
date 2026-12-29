#include <QApplication>
#include "MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    MainWindow window;
    window.setWindowTitle("Greenhouse Data");
    window.resize(1540, 720);
    window.setStyleSheet("background-color: #3498dbi;");
    window.setAutoFillBackground(true);
    QPalette palette = window.palette();
    palette.setColor(QPalette::Window, QColor(52, 152, 219));
    window.setPalette(palette);

    window.show();

    return app.exec();
}

