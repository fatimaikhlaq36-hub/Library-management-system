// ===========================================================================
//  Library Management System
//  Data Structures (209111) - Assignment 2
//  C++  |  Qt Widgets  |  Singly, Doubly and Circular Linked Lists
// ===========================================================================

#include <QApplication>
#include <QFont>

#include "gui/MainWindow.h"
#include "gui/Theme.h"

int main(int argc, char *argv[])
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
#endif
    QApplication app(argc, argv);
    QApplication::setApplicationName("Library Management System");
    QApplication::setStyle("Fusion");   // same look on Windows, macOS and Linux

    QFont font("Segoe UI", 10);
    font.setFamilies({"Segoe UI", "Inter", "Helvetica Neue", "Arial"});
    QApplication::setFont(font);
    app.setStyleSheet(Theme::styleSheet());

    MainWindow window;
    window.show();
    return app.exec();
}
