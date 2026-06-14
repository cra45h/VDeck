#include "mainwindow.h"
#include <QFontDatabase>
#include <QDebug>
#include <QApplication>


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    int id = QFontDatabase::addApplicationFont(":/agents/font.ttf");
    QString fontFamily = "Arial";  // Fallback
    if (id != -1) {
        QStringList families = QFontDatabase::applicationFontFamilies(id);
        if (!families.isEmpty()) {
            fontFamily = families.at(0);
        }
    }



    // Optional: Set default font for app
    QFont font(fontFamily);
    a.setFont(font);


    MainWindow w;
    w.show();
    return a.exec();
}
