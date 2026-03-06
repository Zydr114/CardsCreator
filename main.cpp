#include "mainwindow.h"

#include <QApplication>
#include <QIcon>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setWindowIcon(QIcon(":/image/assets/CardsCreator_Icon_noBg_Gemini_Generated.png"));
    MainWindow w;
    w.show();
    return a.exec();
}
