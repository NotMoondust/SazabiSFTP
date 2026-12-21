#include <QApplication>
#include <QMainWindow>
#include <QIcon>
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QMainWindow window;
    QIcon icon("resources/Sazabi.png");


    window.setWindowTitle("SazabiSFTP");
    window.resize(1100, 700);
    window.setWindowIcon(icon);


    window.show();

    return app.exec();
}
