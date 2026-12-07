#include <QApplication>

#include "AppController.h"
#include "MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    AppController controller;
    MainWindow window(&controller);
    window.resize(1000, 620);
    window.show();

    return app.exec();
}