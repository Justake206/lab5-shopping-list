#include <QApplication>
#include "mainwindow.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    MainWindow window;
    window.show();

    // Цикл событий обязателен: без него не доставляются сигналы модели,
    // клики по кнопкам и двойной клик по ячейке не работают.
    return app.exec();
}